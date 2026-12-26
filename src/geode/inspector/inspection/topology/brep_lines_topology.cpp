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

#include <geode/inspector/inspection/topology/brep_lines_topology.hpp>

#include <optional>

#include <absl/algorithm/container.h>
#include <absl/strings/str_join.h>

#include <geode/basic/cancellation.hpp>
#include <geode/basic/logger.hpp>
#include <geode/basic/progress_logger.hpp>

#include <geode/mesh/core/edged_curve.hpp>
#include <geode/mesh/core/solid_mesh.hpp>

#include <geode/model/helpers/component_mesh_edges.hpp>
#include <geode/model/mixin/core/block.hpp>
#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/core/brep.hpp>

#include <geode/inspector/inspection/topology/internal/topology_helpers.hpp>

namespace
{
    std::string embedding_label(
        const geode::BRep& brep, const geode::ComponentID& embedding )
    {
        const auto name = brep.component( embedding.id ).name();
        const auto id = embedding.id.string();
        return absl::StrCat( embedding.type.get(), " ",
            name ? name.value() : id, " (", id, ")" );
    }

    std::optional< std::string > line_multiply_embedded_message(
        const geode::BRep& brep, const geode::Line3D& line )
    {
        std::vector< std::string > embedding_labels;
        bool embedded_in_block{ false };
        for( const auto& embedding : brep.embeddings( line.id() ) )
        {
            if( !brep.component( embedding.id ).is_active() )
            {
                continue;
            }
            if( embedding.type == geode::Block3D::component_type_static() )
            {
                embedded_in_block = true;
            }
            embedding_labels.push_back( embedding_label( brep, embedding ) );
        }
        if( embedding_labels.size() < 2 || !embedded_in_block )
        {
            return std::nullopt;
        }
        return absl::StrCat( "Line ",
            line.name().value_or( line.id().string() ), " (",
            line.id().string(),
            ") is embedded in several components including a Block: ",
            absl::StrJoin( embedding_labels, ", " ) );
    }
} // namespace

namespace geode
{
    index_t BRepLinesTopologyInspectionResult::nb_issues() const
    {
        return lines_not_meshed.nb_issues()
               + lines_not_embedded_nor_incident.nb_issues()
               + lines_multiply_embedded.nb_issues()
               + unique_vertices_linked_to_line_with_wrong_relationship_to_surface
                     .nb_issues()
               + lines_not_linked_to_a_unique_vertex.nb_issues()
               + unique_vertices_linked_to_a_line_with_invalid_embeddings
                     .nb_issues()
               + unique_vertices_linked_to_a_single_and_invalid_line.nb_issues()
               + unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner
                     .nb_issues()
               + line_edges_with_wrong_component_edges_around.nb_issues();
    }

    std::string BRepLinesTopologyInspectionResult::string() const
    {
        std::string message;
        if( lines_not_meshed.nb_issues() != 0 )
        {
            absl::StrAppend( &message, lines_not_meshed.string() );
        }
        if( lines_not_embedded_nor_incident.nb_issues() != 0 )
        {
            absl::StrAppend(
                &message, lines_not_embedded_nor_incident.string() );
        }
        if( lines_multiply_embedded.nb_issues() != 0 )
        {
            absl::StrAppend( &message, lines_multiply_embedded.string() );
        }
        if( unique_vertices_linked_to_line_with_wrong_relationship_to_surface
                .nb_issues()
            != 0 )
        {
            absl::StrAppend( &message,
                unique_vertices_linked_to_line_with_wrong_relationship_to_surface
                    .string(),
                "\n" );
        }
        if( lines_not_linked_to_a_unique_vertex.nb_issues() != 0 )
        {
            absl::StrAppend(
                &message, lines_not_linked_to_a_unique_vertex.string() );
        }
        if( unique_vertices_linked_to_a_line_with_invalid_embeddings.nb_issues()
            != 0 )
        {
            absl::StrAppend( &message,
                unique_vertices_linked_to_a_line_with_invalid_embeddings
                    .string() );
        }
        if( unique_vertices_linked_to_a_single_and_invalid_line.nb_issues()
            != 0 )
        {
            absl::StrAppend( &message,
                unique_vertices_linked_to_a_single_and_invalid_line.string(),
                "\n" );
        }
        if( unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner
                .nb_issues()
            != 0 )
        {
            absl::StrAppend( &message,
                unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner
                    .string() );
        }
        if( line_edges_with_wrong_component_edges_around.nb_issues() != 0 )
        {
            absl::StrAppend( &message,
                line_edges_with_wrong_component_edges_around.string() );
        }
        if( !message.empty() )
        {
            return message;
        }
        return "no issues with Lines topology \n";
    }

    std::string BRepLinesTopologyInspectionResult::inspection_type() const
    {
        return "Lines topology inspection";
    }

    BRepLinesTopology::BRepLinesTopology( const BRep& brep ) : brep_( brep ) {}

    bool BRepLinesTopology::brep_lines_topology_is_valid(
        index_t unique_vertex_index ) const
    {
        bool part_of_active_line{ false };
        for( const auto& cmv :
            brep_.component_mesh_vertices( unique_vertex_index ) )
        {
            if( cmv.component_id.type == Line3D::component_type_static()
                && brep_.line( cmv.component_id.id ).is_active() )
            {
                part_of_active_line = true;
                break;
            }
        }
        if( !part_of_active_line )
        {
            return true;
        }
        if( vertex_is_part_of_invalid_embedded_line( unique_vertex_index )
            || vertex_is_part_of_invalid_single_line( unique_vertex_index )
            || vertex_is_part_of_line_with_wrong_relationships_to_surface(
                unique_vertex_index )
            || vertex_has_lines_but_is_not_a_corner( unique_vertex_index ) )
        {
            return false;
        }
        return true;
    }

    bool BRepLinesTopology::line_is_meshed( const Line3D& line ) const
    {
        const auto& line_mesh = line.mesh();
        return line_mesh.nb_vertices() != 0 && line_mesh.nb_edges() != 0;
    }

    bool BRepLinesTopology::line_vertices_are_associated_to_unique_vertices(
        const Line3D& line ) const
    {
        return internal::
            model_component_vertices_are_associated_to_unique_vertices(
                brep_, line.component_id(), line.mesh() );
    }

    std::optional< std::string >
        BRepLinesTopology::vertex_is_part_of_invalid_embedded_line(
            index_t unique_vertex_index ) const
    {
        for( const auto& line_cmv :
            brep_.component_mesh_vertices( unique_vertex_index ) )
        {
            if( line_cmv.component_id.type != Line3D::component_type_static() )
            {
                continue;
            }
            const auto& line_id = line_cmv.component_id.id;
            const auto& line = brep_.line( line_id );
            if( !line.is_active() )
            {
                continue;
            }
            for( const auto& embedding : brep_.embeddings( line_id ) )
            {
                if( brep_.Relationships::is_boundary( line_id, embedding.id ) )
                {
                    return absl::StrCat( "unique vertex ", unique_vertex_index,
                        " is part of line ",
                        line.name().value_or( line_id.string() ), " (",
                        line_id.string(),
                        "), which is both boundary and embedded in ",
                        embedding_label( brep_, embedding ), "." );
                }
                if( embedding.type == Block3D::component_type_static()
                    && !internal::brep_blocks_are_meshed( brep_ ) )
                {
                    continue;
                }
                if( !absl::c_any_of(
                        brep_.component_mesh_vertices( unique_vertex_index ),
                        [&embedding]( const ComponentMeshVertex& cmv ) {
                            return cmv.component_id == embedding;
                        } ) )
                {
                    return absl::StrCat( "unique vertex ", unique_vertex_index,
                        " is part of Line ",
                        line.name().value_or( line_id.string() ), " (",
                        line_id.string(), "), which is embedded in ",
                        embedding_label( brep_, embedding ),
                        ", but the unique vertex is not linked to the ",
                        embedding.type.get(), " mesh vertices." );
                }
            }
        }
        return std::nullopt;
    }

    std::optional< std::string >
        BRepLinesTopology::vertex_is_part_of_invalid_single_line(
            index_t unique_vertex_index ) const
    {
        const auto line_uuids = internal::components_uuids(
            brep_, unique_vertex_index, Line3D::component_type_static() );
        if( line_uuids.size() != 1 )
        {
            return std::nullopt;
        }
        const auto& line_id = line_uuids[0];
        const auto& line = brep_.line( line_id );
        if( !line.is_active() )
        {
            return std::nullopt;
        }
        if( auto message = internal::line_end_not_a_corner_message(
                brep_, unique_vertex_index ) )
        {
            return message;
        }
        const auto surface_uuids = internal::components_uuids(
            brep_, unique_vertex_index, Surface3D::component_type_static() );
        const auto block_uuids = internal::components_uuids(
            brep_, unique_vertex_index, Block3D::component_type_static() );
        if( brep_.nb_embedding_surfaces( line ) < 1
            && brep_.nb_incidences( line_id ) < 1 )
        {
            return std::nullopt;
        }
        if( surface_uuids.size() == 1 )
        {
            if( !brep_.Relationships::is_internal( line_id, surface_uuids[0] )
                && !( brep_.Relationships::nb_embeddings( surface_uuids[0] ) > 0
                      || brep_.Relationships::is_boundary(
                          line_id, surface_uuids[0] ) ) )
            {
                return absl::StrCat( "unique vertex ", unique_vertex_index,
                    " is part of only one Line ",
                    line.name().value_or( line_id.string() ), " (",
                    line_id.string(), "), and only one Surface ",
                    brep_.surface( surface_uuids[0] )
                        .name()
                        .value_or( surface_uuids[0].string() ),
                    " (", surface_uuids[0].string(),
                    "), but the Line is neither embedded in the "
                    "Surface, nor boundary of the Surface while the "
                    "Surface is embedded in a Block." );
            }
        }
        else if( surface_uuids.empty() )
        {
            if( !internal::brep_blocks_are_meshed( brep_ ) )
            {
                return std::nullopt;
            }
            if( block_uuids.size() != 1 )
            {
                return absl::StrCat( "unique vertex ", unique_vertex_index,
                    " is part of only one Line ",
                    line.name().value_or( line_id.string() ), " (",
                    line_id.string(), "), no Surfaces, but is part of ",
                    block_uuids.size(), " Blocks, instead of one." );
            }
            if( !brep_.Relationships::is_internal( line_id, block_uuids[0] ) )
            {
                return absl::StrCat( "unique vertex ", unique_vertex_index,
                    " is part of only one Line ",
                    line.name().value_or( line_id.string() ), " (",
                    line_id.string(),
                    "), no Surfaces, one Block, but the Line is not "
                    "internal to the Block." );
            }
        }
        else
        {
            const auto corner_uuids = internal::components_uuids(
                brep_, unique_vertex_index, Corner3D::component_type_static() );
            for( const auto& surface_id : surface_uuids )
            {
                // The Line touches this Surface only by the Corner
                if( absl::c_any_of( corner_uuids,
                        [this, &surface_id]( const uuid& corner_id ) {
                            return brep_.Relationships::is_internal(
                                corner_id, surface_id );
                        } ) )
                {
                    continue;
                }
                const auto& surface = brep_.surface( surface_id );
                if( !brep_.is_boundary( line, surface )
                    && !brep_.is_internal( line, surface ) )
                {
                    return absl::StrCat( "unique vertex ", unique_vertex_index,
                        " is part of only one Line ",
                        line.name().value_or( line_id.string() ), " (",
                        line_id.string(),
                        "), and multiple Surfaces, but the Line is "
                        "neither internal nor boundary of Surface ",
                        surface.name().value_or( surface_id.string() ), " (",
                        surface_id.string(), "), in which the vertex is." );
                }
            }
        }
        return std::nullopt;
    }

    std::optional< std::string > BRepLinesTopology::
        vertex_is_part_of_line_with_wrong_relationships_to_surface(
            index_t unique_vertex_index ) const
    {
        for( const auto& cmv :
            brep_.component_mesh_vertices( unique_vertex_index ) )
        {
            if( cmv.component_id.type != Line3D::component_type_static() )
            {
                continue;
            }
            const auto& line = brep_.line( cmv.component_id.id );
            if( !line.is_active() || line.mesh().nb_edges() == 0 )
            {
                continue;
            }
            const auto cme = geode::component_mesh_edges( brep_, line, 0 );
            for( const auto& incident_surface : brep_.incidences( line ) )
            {
                if( !incident_surface.is_active() )
                {
                    continue;
                }
                if( !cme.surface_edges.contains( incident_surface.id() ) )
                {
                    return absl::StrCat( "unique vertex ", unique_vertex_index,
                        " is part of Line ",
                        line.name().value_or( line.id().string() ), " (",
                        line.id().string(), "), which is boundary of Surface ",
                        incident_surface.name().value_or(
                            incident_surface.id().string() ),
                        " (", incident_surface.id().string(),
                        "), but Line edge 0 is not part of this surface" );
                }
                if( cme.surface_edges.at( incident_surface.id() ).size() != 1 )
                {
                    return absl::StrCat( "unique vertex ", unique_vertex_index,
                        " is part of Line ",
                        line.name().value_or( line.id().string() ), " (",
                        cmv.component_id.id.string(),
                        "), which is boundary of Surface ",
                        incident_surface.name().value_or(
                            incident_surface.id().string() ),
                        " (", incident_surface.id().string(),
                        ") but has several surface edges of this surface "
                        "around Line edge 0" );
                }
            }
            for( const auto& embedding_surface :
                brep_.embedding_surfaces( line ) )
            {
                if( !embedding_surface.is_active() )
                {
                    continue;
                }
                if( !cme.surface_edges.contains( embedding_surface.id() ) )
                {
                    return absl::StrCat( "unique vertex ", unique_vertex_index,
                        " is part of Line ",
                        line.name().value_or( line.id().string() ), " (",
                        cmv.component_id.id.string(),
                        "), which is embedded in Surface ",
                        embedding_surface.name().value_or(
                            embedding_surface.id().string() ),
                        " (", embedding_surface.id().string(),
                        "), but has no surface edge around Line edge 0" );
                }
                if( cme.surface_edges.at( embedding_surface.id() ).size() <= 1 )
                {
                    return absl::StrCat( "unique vertex ", unique_vertex_index,
                        " is part of Line ",
                        line.name().value_or( line.id().string() ), " (",
                        cmv.component_id.id.string(),
                        "), which is embedded in Surface ",
                        embedding_surface.name().value_or(
                            embedding_surface.id().string() ),
                        " (", embedding_surface.id().string(),
                        ") but doesn't cut it (should have more than 1 Surface "
                        "edge around Line edge 0)" );
                }
            }
            if( brep_.nb_incidences( cmv.component_id.id ) == 0
                && brep_.nb_embedding_surfaces( line ) == 0 )
            {
                for( const auto& [surface_id, _] : cme.surface_edges )
                {
                    if( brep_.surface( surface_id ).is_active() )
                    {
                        return absl::StrCat( "unique vertex ",
                            unique_vertex_index, " is part of Line ",
                            line.name().value_or( line.id().string() ), " (",
                            cmv.component_id.id.string(),
                            "), which should be internal or boundary to "
                            "Surface ",
                            brep_.surface( surface_id )
                                .name()
                                .value_or( surface_id.string() ),
                            " (", surface_id.string(), ")" );
                    }
                }
            }
        }
        return std::nullopt;
    }

    std::optional< std::string >
        BRepLinesTopology::vertex_has_lines_but_is_not_a_corner(
            index_t unique_vertex_index ) const
    {
        index_t nb_lines{ 0 };
        bool is_a_corner{ false };
        for( const auto& cmv :
            brep_.component_mesh_vertices( unique_vertex_index ) )
        {
            if( cmv.component_id.type == Corner3D::component_type_static() )
            {
                is_a_corner = true;
            }
            else if( cmv.component_id.type == Line3D::component_type_static()
                     && brep_.line( cmv.component_id.id ).is_active() )
            {
                nb_lines++;
            }
        }
        if( nb_lines > 1 && !is_a_corner )
        {
            return absl::StrCat( "unique vertex ", unique_vertex_index,
                " is part of multiple Lines but is not a Corner." );
        }
        return std::nullopt;
    }

    std::optional< std::string >
        BRepLinesTopology::line_edge_has_wrong_component_edges_around(
            const Line3D& line, const index_t edge_index ) const
    {
        const auto cme = component_mesh_edges( brep_, line, edge_index );
        for( const auto& [surface_id, surface_edges] : cme.surface_edges )
        {
            const auto& surface = brep_.surface( surface_id );
            if( !surface.is_active() )
            {
                continue;
            }
            if( brep_.is_boundary( line, surface ) )
            {
                if( surface_edges.size() != 1 )
                {
                    return absl::StrCat( "Line ",
                        line.name().value_or( line.id().string() ), " (",
                        line.id().string(), ") is boundary of Surface ",
                        surface.name().value_or( surface_id.string() ), " (",
                        surface_id.string(), "), but has ",
                        surface_edges.size(),
                        " edges of this Surface around edge ", edge_index,
                        ", it should be 1." );
                }
                continue;
            }
            if( brep_.is_internal( line, surface ) )
            {
                if( surface_edges.size() != 2 )
                {
                    return absl::StrCat( "Line with uuid '", line.id().string(),
                        "' is internal to Surface ",
                        surface.name().value_or( surface_id.string() ), " (",
                        surface_id.string(), "), but has ",
                        surface_edges.size(),
                        " edges of this surface around edge ", edge_index,
                        ", it should be 2." );
                }
                continue;
            }
            return absl::StrCat( "Line with uuid '", line.id().string(),
                "' has edge with id ", edge_index, " in common with Surface ",
                surface.name().value_or( surface_id.string() ), " (",
                surface_id.string(),
                "), but is neither boundary of nor internal to it." );
        }
        for( const auto& embedding_surface : brep_.embedding_surfaces( line ) )
        {
            if( !embedding_surface.is_active() )
            {
                continue;
            }
            if( !cme.surface_edges.contains( embedding_surface.id() ) )
            {
                return absl::StrCat( "Line ",
                    line.name().value_or( line.id().string() ), " (",
                    line.id().string(), ") is embedded in Surface ",
                    embedding_surface.name().value_or(
                        embedding_surface.id().string() ),
                    " (", embedding_surface.id().string(), ") but edge ",
                    edge_index, " has no common edge with the surface" );
            }
        }
        for( const auto& incident_surface : brep_.incidences( line ) )
        {
            if( !incident_surface.is_active() )
            {
                continue;
            }
            if( !cme.surface_edges.contains( incident_surface.id() ) )
            {
                return absl::StrCat( "Line ",
                    line.name().value_or( line.id().string() ), " (",
                    line.id().string(), ") is incident to Surface ",
                    incident_surface.name().value_or(
                        incident_surface.id().string() ),
                    " (", incident_surface.id().string(), ") but edge ",
                    edge_index, " has no common edge with the surface" );
            }
        }
        for( const auto& [block_id, block_edges] : cme.block_edges )
        {
            const auto& block = brep_.block( block_id );
            if( block.is_active() && brep_.is_internal( line, block ) )
            {
                if( block_edges.size() != 1 )
                {
                    return absl::StrCat( "Line ",
                        line.name().value_or( line.id().string() ), " (",
                        line.id().string(), ") is internal to Block ",
                        block.name().value_or( block_id.string() ), " (",
                        block_id.string(), "), but has ", block_edges.size(),
                        " edges of this Block around it, it should be 1." );
                }
                continue;
            }
        }
        for( const auto& embedding_block : brep_.embedding_blocks( line ) )
        {
            if( !embedding_block.is_active()
                || embedding_block.mesh().nb_polyhedra() == 0 )
            {
                continue;
            }
            if( !cme.block_edges.contains( embedding_block.id() ) )
            {
                return absl::StrCat( "Line ",
                    line.name().value_or( line.id().string() ), " (",
                    line.id().string(), ") is embedded in Block ",
                    embedding_block.name().value_or(
                        embedding_block.id().string() ),
                    " (", embedding_block.id().string(), ") but edge ",
                    edge_index, " has no common edge with the block" );
            }
        }
        return std::nullopt;
    }

    BRepLinesTopologyInspectionResult
        BRepLinesTopology::inspect_lines_topology() const
    {
        BRepLinesTopologyInspectionResult result;
        ProgressLogger logger{ Logger::LEVEL::debug,
            "Inspecting lines topology",
            brep_.nb_active_lines() + brep_.nb_unique_vertices() };
        for( const auto& line : brep_.active_lines() )
        {
            logger.increment();
            if( !line_is_meshed( brep_.line( line.id() ) ) )
            {
                result.lines_not_meshed.add_issue( line.id(),
                    absl::StrCat( "Line ",
                        line.name().value_or( line.id().string() ), " (",
                        line.id().string(), ") is not meshed" ) );
            }
            if( brep_.nb_embeddings( line.id() ) == 0
                && brep_.nb_incidences( line.id() ) == 0 )
            {
                result.lines_not_embedded_nor_incident.add_issue(
                    line.id(), absl::StrCat( "Line ",
                                   line.name().value_or( line.id().string() ),
                                   " (", line.id().string(),
                                   ") is neither embedded nor incident" ) );
            }
            if( const auto message =
                    line_multiply_embedded_message( brep_, line ) )
            {
                result.lines_multiply_embedded.add_issue(
                    line.id(), message.value() );
            }
            auto line_result = internal::
                model_component_vertices_not_associated_to_unique_vertices(
                    brep_, line.component_id(), line.mesh() );
            if( line_result.nb_issues() != 0 )
            {
                line_result.set_description( absl::StrCat( "Line ",
                    line.name().value_or( line.id().string() ), " (",
                    line.id().string(), ")" ) );
                result.lines_not_linked_to_a_unique_vertex.add_issues_to_map(
                    line.id(), std::move( line_result ) );
                /// Next test may result in SegFaults if component vertices are
                /// not associated to unique vertices
                continue;
            }
            InspectionIssues< index_t > line_edges_with_wrong_cme{ absl::StrCat(
                "Line ", line.name().value_or( line.id().string() ), " (",
                line.id().string(), ")" ) };
            for( const auto edge_id : Range{ line.mesh().nb_edges() } )
            {
                Cancellation::check();
                if( const auto problem_message =
                        line_edge_has_wrong_component_edges_around(
                            line, edge_id ) )
                {
                    line_edges_with_wrong_cme.add_issue(
                        edge_id, problem_message.value() );
                }
            }
            if( line_edges_with_wrong_cme.nb_issues() != 0 )
            {
                result.line_edges_with_wrong_component_edges_around
                    .add_issues_to_map(
                        line.id(), std::move( line_edges_with_wrong_cme ) );
            }
        }
        for( const auto unique_vertex_id : Range{ brep_.nb_unique_vertices() } )
        {
            internal::add_unique_vertex_issue(
                result.unique_vertices_linked_to_a_line_with_invalid_embeddings,
                unique_vertex_id, [&] {
                    return vertex_is_part_of_invalid_embedded_line(
                        unique_vertex_id );
                } );
            internal::add_unique_vertex_issue(
                result
                    .unique_vertices_linked_to_line_with_wrong_relationship_to_surface,
                unique_vertex_id, [&] {
                    return vertex_is_part_of_line_with_wrong_relationships_to_surface(
                        unique_vertex_id );
                } );
            internal::add_unique_vertex_issue(
                result.unique_vertices_linked_to_a_single_and_invalid_line,
                unique_vertex_id, [&] {
                    return vertex_is_part_of_invalid_single_line(
                        unique_vertex_id );
                } );
            internal::add_unique_vertex_issue(
                result
                    .unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner,
                unique_vertex_id, [&] {
                    return vertex_has_lines_but_is_not_a_corner(
                        unique_vertex_id );
                } );
            internal::increment_unique_vertices_progress(
                logger, unique_vertex_id, brep_.nb_unique_vertices() );
        }
        return result;
    }
} // namespace geode
