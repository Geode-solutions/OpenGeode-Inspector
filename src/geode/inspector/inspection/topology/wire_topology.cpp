/*
 * Copyright (c) 2019 - 2026 Geode-solutions
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 */

#include <geode/inspector/inspection/topology/wire_topology.hpp>

#include <numeric>

#include <absl/container/flat_hash_map.h>
#include <absl/container/flat_hash_set.h>

#include <async++.h>

#include <geode/basic/cancellation.hpp>
#include <geode/basic/logger.hpp>
#include <geode/basic/pimpl_impl.hpp>
#include <geode/basic/progress_logger.hpp>

#include <geode/mesh/core/edged_curve.hpp>
#include <geode/mesh/core/point_set.hpp>

#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/inspection/topology/internal/unique_vertices_links.hpp>

#include <geode/inspector/inspection/internal/inspection_progress.hpp>

namespace
{
    // Union-find on the active Lines of the Wire, Lines sharing a unique
    // vertex being in the same chain
    class LinesChains
    {
    public:
        explicit LinesChains( const geode::Wire& wire )
        {
            for( const auto& line : wire.active_lines() )
            {
                line_to_index_.emplace( line.id(), lines_.size() );
                lines_.push_back( line.id() );
            }
            parents_.resize( lines_.size() );
            std::iota( parents_.begin(), parents_.end(), geode::index_t{ 0 } );
            for( const auto unique_vertex :
                geode::Range{ wire.nb_unique_vertices() } )
            {
                geode::Cancellation::check();
                geode::index_t first_line{ geode::NO_ID };
                for( const auto& cmv :
                    wire.component_mesh_vertices( unique_vertex ) )
                {
                    const auto line_itr =
                        line_to_index_.find( cmv.component_id.id );
                    if( line_itr == line_to_index_.end() )
                    {
                        continue;
                    }
                    if( first_line == geode::NO_ID )
                    {
                        first_line = line_itr->second;
                        continue;
                    }
                    merge( first_line, line_itr->second );
                }
            }
        }

        // Chains of Lines, each chain being the list of its Lines uuids,
        // ordered by first Line of the Wire
        std::vector< std::vector< geode::uuid > > chains() const
        {
            std::vector< std::vector< geode::uuid > > result;
            absl::flat_hash_map< geode::index_t, geode::index_t > root_to_chain;
            for( const auto line : geode::Indices{ lines_ } )
            {
                const auto root = find( line );
                const auto chain_itr =
                    root_to_chain.try_emplace( root, result.size() );
                if( chain_itr.second )
                {
                    result.emplace_back();
                }
                result[chain_itr.first->second].push_back( lines_[line] );
            }
            return result;
        }

    private:
        geode::index_t find( geode::index_t line ) const
        {
            while( parents_[line] != line )
            {
                line = parents_[line];
            }
            return line;
        }

        void merge( geode::index_t line0, geode::index_t line1 )
        {
            const auto root0 = find( line0 );
            const auto root1 = find( line1 );
            if( root0 != root1 )
            {
                parents_[std::max( root0, root1 )] = std::min( root0, root1 );
            }
        }

    private:
        std::vector< geode::uuid > lines_;
        absl::flat_hash_map< geode::uuid, geode::index_t > line_to_index_;
        std::vector< geode::index_t > parents_;
    };
} // namespace

namespace geode
{
    index_t WireTopologyInspectionResult::nb_issues() const
    {
        return corners.nb_issues() + lines.nb_issues()
               + unique_vertices_not_linked_to_any_component.nb_issues()
               + unique_vertices_linked_to_inexistant_cmv.nb_issues()
               + unique_vertices_nonbijectively_linked_to_cmv.nb_issues()
               + disconnected_chains.nb_issues() + closed_chains.nb_issues();
    }

    std::string WireTopologyInspectionResult::string() const
    {
        return absl::StrCat( corners.string(), lines.string(),
            unique_vertices_not_linked_to_any_component.string(),
            unique_vertices_linked_to_inexistant_cmv.string(),
            unique_vertices_nonbijectively_linked_to_cmv.string(),
            disconnected_chains.string(), closed_chains.string() );
    }

    std::string WireTopologyInspectionResult::inspection_type() const
    {
        return "Model topology inspection";
    }

    class WireTopologyInspector::Impl
    {
    public:
        Impl( const Wire& wire ) : wire_( wire ) {}

    private:
        std::optional< index_t > component_nb_vertices(
            const ComponentID& component_id ) const
        {
            if( component_id.type == Corner1D::component_type_static()
                && wire_.has_corner( component_id.id ) )
            {
                return wire_.corner( component_id.id ).mesh().nb_vertices();
            }
            if( component_id.type == Line1D::component_type_static()
                && wire_.has_line( component_id.id ) )
            {
                return wire_.line( component_id.id ).mesh().nb_vertices();
            }
            return std::nullopt;
        }

        [[nodiscard]] auto nb_vertices_getter() const
        {
            return [this]( const ComponentID& component_id ) {
                return component_nb_vertices( component_id );
            };
        }

    public:
        bool
            wire_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex()
                const
        {
            return internal::
                unique_vertices_are_bijectively_linked_to_an_existing_component_vertex(
                    wire_, nb_vertices_getter() );
        }

        bool wire_is_connected() const
        {
            return LinesChains{ wire_ }.chains().size() < 2;
        }

        bool wire_is_open() const
        {
            return closed_chains().empty();
        }

        void add_unique_vertices_with_wrong_cmv_link(
            WireTopologyInspectionResult& wire_issues ) const
        {
            internal::add_unique_vertices_with_wrong_cmv_link( wire_,
                nb_vertices_getter(),
                wire_issues.unique_vertices_not_linked_to_any_component,
                wire_issues.unique_vertices_linked_to_inexistant_cmv,
                wire_issues.unique_vertices_nonbijectively_linked_to_cmv );
        }

        void add_disconnected_chains( InspectionIssues< uuid >& issues ) const
        {
            const auto chains = LinesChains{ wire_ }.chains();
            if( chains.size() < 2 )
            {
                return;
            }
            for( const auto chain_id : Range{ 1, chains.size() } )
            {
                for( const auto& line_id : chains[chain_id] )
                {
                    issues.add_issue( line_id,
                        absl::StrCat( "Line ",
                            wire_.line( line_id ).name().value_or(
                                line_id.string() ),
                            " (", line_id.string(), ") is in chain ", chain_id,
                            " of the ", chains.size(),
                            " chains of Lines of the Wire, which is not "
                            "connected to the first chain (chain 0): a Wire is "
                            "a single connected chain" ) );
                }
            }
        }

        void add_closed_chains( InspectionIssues< uuid >& issues ) const
        {
            for( const auto& chain : closed_chains() )
            {
                const auto& line_id = chain.front();
                issues.add_issue( line_id,
                    absl::StrCat( "Line ",
                        wire_.line( line_id ).name().value_or(
                            line_id.string() ),
                        " (", line_id.string(), ") is in a closed chain of ",
                        chain.size(),
                        " Line(s) without any end (no unique vertex shared "
                        "by exactly one Line edge): a Wire must be open" ) );
            }
        }

        bool wire_topology_is_valid(
            const WireTopologyInspector& topology_inspector ) const
        {
            if( wire_.nb_unique_vertices() == 0 )
            {
                return false;
            }
            if( !wire_meshed_components_are_linked_to_unique_vertices(
                    topology_inspector ) )
            {
                return false;
            }
            if( !wire_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex() )
            {
                return false;
            }
            for( const auto unique_vertex_id :
                Range{ wire_.nb_unique_vertices() } )
            {
                Cancellation::check();
                try
                {
                    if( !topology_inspector.wire_corner_topology_is_valid(
                            unique_vertex_id )
                        || !topology_inspector.wire_lines_topology_is_valid(
                            unique_vertex_id ) )
                    {
                        return false;
                    }
                }
                catch( const std::exception& )
                {
                    // Wrong links to components
                    return false;
                }
            }
            for( const auto& corner : wire_.active_corners() )
            {
                if( topology_inspector
                        .corner_is_incident_to_more_than_two_lines( corner ) )
                {
                    return false;
                }
            }
            return wire_is_connected() && wire_is_open();
        }

        WireTopologyInspectionResult inspect_wire_topology(
            const WireTopologyInspector& topology_inspector ) const
        {
            WireTopologyInspectionResult result;
            // One step for the unique vertices links, one per component
            // inspection
            ProgressLogger progress{ ProgressLogger::root, Logger::LEVEL::info,
                "Inspecting Wire topology", 5 };
            internal::inspection_step(
                progress, "Unique vertices links", [this, &result] {
                    add_unique_vertices_with_wrong_cmv_link( result );
                } );
            if( internal::has_link_beyond_component_mesh(
                    wire_, nb_vertices_getter() ) )
            {
                Logger::warning( "[WireTopologyInspector] Unique vertices "
                                 "are linked to vertices beyond their "
                                 "component mesh, component topology "
                                 "inspections are skipped" );
                progress.increment( 4 );
                return result;
            }
            async::parallel_invoke(
                internal::inspection_task( progress, "Corners topology",
                    [&result, &topology_inspector] {
                        result.corners =
                            topology_inspector.inspect_corners_topology();
                    } ),
                internal::inspection_task( progress, "Lines topology",
                    [&result, &topology_inspector] {
                        result.lines =
                            topology_inspector.inspect_lines_topology();
                    } ),
                internal::inspection_task( progress, "Disconnected chains",
                    [&result, this] {
                        add_disconnected_chains( result.disconnected_chains );
                    } ),
                internal::inspection_task(
                    progress, "Closed chains", [&result, this] {
                        add_closed_chains( result.closed_chains );
                    } ) );
            return result;
        }

    private:
        // Chains of Lines without any end, each chain being the list of its
        // Lines uuids. A chain without any Line edge is not closed.
        std::vector< std::vector< geode::uuid > > closed_chains() const
        {
            absl::flat_hash_map< index_t, index_t > nb_edges_per_vertex;
            absl::flat_hash_set< uuid > lines_with_end;
            for( const auto& line : wire_.active_lines() )
            {
                const auto& mesh = line.mesh();
                for( const auto edge_id : Range{ mesh.nb_edges() } )
                {
                    Cancellation::check();
                    for( const auto edge_vertex : LRange{ 2 } )
                    {
                        const auto unique_vertex = wire_.unique_vertex(
                            { line.component_id(), mesh.edge_vertex( { edge_id,
                                                       edge_vertex } ) } );
                        if( unique_vertex == NO_ID )
                        {
                            // Reported by the links inspection
                            lines_with_end.insert( line.id() );
                            continue;
                        }
                        nb_edges_per_vertex[unique_vertex]++;
                    }
                }
            }
            for( const auto& line : wire_.active_lines() )
            {
                const auto& mesh = line.mesh();
                for( const auto edge_id : Range{ mesh.nb_edges() } )
                {
                    Cancellation::check();
                    for( const auto edge_vertex : LRange{ 2 } )
                    {
                        const auto unique_vertex = wire_.unique_vertex(
                            { line.component_id(), mesh.edge_vertex( { edge_id,
                                                       edge_vertex } ) } );
                        if( unique_vertex != NO_ID
                            && nb_edges_per_vertex.at( unique_vertex ) == 1 )
                        {
                            lines_with_end.insert( line.id() );
                        }
                    }
                }
            }
            std::vector< std::vector< geode::uuid > > result;
            for( auto& chain : LinesChains{ wire_ }.chains() )
            {
                bool has_edge{ false };
                bool has_end{ false };
                for( const auto& line_id : chain )
                {
                    has_edge |= wire_.line( line_id ).mesh().nb_edges() != 0;
                    has_end |= lines_with_end.contains( line_id );
                }
                if( has_edge && !has_end )
                {
                    result.push_back( std::move( chain ) );
                }
            }
            return result;
        }

        bool wire_meshed_components_are_linked_to_unique_vertices(
            const WireTopologyInspector& topology_inspector ) const
        {
            for( const auto& corner : wire_.active_corners() )
            {
                if( topology_inspector.corner_is_meshed( corner )
                    && !topology_inspector
                        .corner_vertices_are_associated_to_unique_vertices(
                            corner ) )
                {
                    return false;
                }
            }
            for( const auto& line : wire_.active_lines() )
            {
                if( topology_inspector.line_is_meshed( line )
                    && !topology_inspector
                        .line_vertices_are_associated_to_unique_vertices(
                            line ) )
                {
                    return false;
                }
            }
            return true;
        }

    private:
        const Wire& wire_;
    };

    WireTopologyInspector::WireTopologyInspector( const Wire& wire )
        : WireCornersTopology( wire ), WireLinesTopology( wire ), impl_( wire )
    {
    }

    WireTopologyInspector::~WireTopologyInspector() = default;

    bool WireTopologyInspector::wire_topology_is_valid() const
    {
        return impl_->wire_topology_is_valid( *this );
    }

    bool WireTopologyInspector::
        wire_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex()
            const
    {
        return impl_
            ->wire_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex();
    }

    bool WireTopologyInspector::wire_is_connected() const
    {
        return impl_->wire_is_connected();
    }

    bool WireTopologyInspector::wire_is_open() const
    {
        return impl_->wire_is_open();
    }

    WireTopologyInspectionResult
        WireTopologyInspector::inspect_wire_topology() const
    {
        return impl_->inspect_wire_topology( *this );
    }
} // namespace geode
