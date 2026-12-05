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

#include <geode/inspector/inspection/topology/internal/expected_nb_cmvs.hpp>

#include <absl/algorithm/container.h>
#include <absl/container/flat_hash_set.h>

#include <geode/basic/logger.hpp>

#include <geode/geometry/point.hpp>

#include <geode/mesh/core/edged_curve.hpp>
#include <geode/mesh/core/solid_mesh.hpp>
#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/mixin/core/block.hpp>
#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/core/brep.hpp>

namespace
{
    template < typename Condition >
    geode::index_t count_cmvs(
        absl::Span< const geode::ComponentMeshVertex > cmvs,
        const Condition& condition )
    {
        geode::index_t counter{ 0 };
        for( const auto& cmv : cmvs )
        {
            if( condition( cmv ) )
            {
                counter++;
            }
        }
        return counter;
    }

    geode::index_t line_on_block_boundary_count( const geode::BRep& brep,
        const geode::Line3D& line,
        const geode::Block3D& block )
    {
        geode::index_t counter{ 0 };
        for( const auto& boundary_surface : brep.boundaries( block ) )
        {
            if( brep.is_boundary( line, boundary_surface ) )
            {
                counter++;
            }
            if( brep.is_internal( line, boundary_surface ) )
            {
                counter += 2;
            }
        }
        counter /= 2;
        return counter;
    }

    // Number of Surfaces bounded by the Line and internal to the Block,
    // nullopt if an active one is not internal to the Block. Like in the count
    // of Surface cmvs, Surfaces are taken from their relation to the Block: an
    // inactive Surface without this relation is ignored
    std::optional< geode::index_t > nb_incident_surfaces_internal_to_block(
        const geode::BRep& brep,
        const geode::Line3D& line,
        const geode::Block3D& block )
    {
        geode::index_t nb_surfaces{ 0 };
        for( const auto& incident_surface : brep.incidences( line ) )
        {
            if( brep.is_internal( incident_surface, block ) )
            {
                nb_surfaces++;
            }
            else if( incident_surface.is_active() )
            {
                return std::nullopt;
            }
        }
        return nb_surfaces;
    }

    // Groups of the Line cmvs ending on the vertex, joined by the polygons
    // around the vertex of the internal Surfaces bounded by these Lines,
    // nullopt if a Surface border edge is not matched to one Line edge
    std::optional< geode::index_t > nb_line_ends_groups(
        const geode::BRep& brep,
        const geode::Block3D& block,
        absl::Span< const geode::ComponentMeshVertex > surface_cmvs,
        absl::Span< const geode::ComponentMeshVertex > line_cmvs )
    {
        std::vector< geode::index_t > line_edge_ends;
        line_edge_ends.reserve( line_cmvs.size() );
        for( const auto& cmv : line_cmvs )
        {
            const auto& line = brep.line( cmv.component_id.id );
            const auto& edges = line.mesh().edges_around_vertex( cmv.vertex );
            if( edges.size() != 1 )
            {
                return std::nullopt;
            }
            line_edge_ends.push_back( brep.unique_vertex( { line.component_id(),
                line.mesh().edge_vertex( edges[0].opposite() ) } ) );
        }
        std::vector< geode::index_t > groups( line_cmvs.size() );
        absl::c_iota( groups, 0 );
        const auto group = [&groups]( geode::index_t line_cmv ) {
            while( groups[line_cmv] != line_cmv )
            {
                line_cmv = groups[line_cmv];
            }
            return line_cmv;
        };
        for( const auto& cmv : surface_cmvs )
        {
            const auto& surface = brep.surface( cmv.component_id.id );
            if( !brep.is_internal( surface, block ) )
            {
                continue;
            }
            const auto& mesh = surface.mesh();
            // One fan per Surface cmv: a second fan on the same mesh vertex
            // is reported by the Surface vertex manifold inspection
            std::optional< geode::index_t > fan_group;
            for( const auto& polygon_vertex :
                mesh.polygons_around_vertex( cmv.vertex ) )
            {
                const geode::PolygonEdge next_edge{ polygon_vertex };
                const auto previous_edge =
                    mesh.previous_polygon_edge( next_edge );
                for( const auto& [edge, end] :
                    { std::pair{ next_edge, geode::local_index_t{ 1 } },
                        std::pair{
                            previous_edge, geode::local_index_t{ 0 } } } )
                {
                    if( mesh.polygon_adjacent( edge ) )
                    {
                        continue;
                    }
                    const auto edge_end =
                        brep.unique_vertex( { surface.component_id(),
                            mesh.polygon_edge_vertex( edge, end ) } );
                    if( absl::c_count( line_edge_ends, edge_end ) != 1 )
                    {
                        return std::nullopt;
                    }
                    const auto line_group =
                        group( static_cast< geode::index_t >(
                            std::distance( line_edge_ends.begin(),
                                absl::c_find( line_edge_ends, edge_end ) ) ) );
                    if( fan_group )
                    {
                        groups[line_group] = fan_group.value();
                    }
                    else
                    {
                        fan_group = line_group;
                    }
                }
            }
        }
        geode::index_t nb_groups{ 0 };
        for( const auto line_cmv : geode::Indices{ groups } )
        {
            if( groups[line_cmv] == line_cmv )
            {
                nb_groups++;
            }
        }
        return nb_groups;
    }

    // Each Corner counts as one Block cmv to compensate the two Line cmvs
    // removed for the two Line ends usually meeting on it. Inside a Block,
    // each group of Line ends joined by Surface polygons around the vertex
    // (e.g. a closed Line with an internal Corner, where an internal Surface
    // touches itself) is compensated
    geode::index_t nb_corner_line_ends_groups( const geode::BRep& brep,
        const geode::Block3D& block,
        const geode::internal::VertexCMVsByComponent& unique_vertex_cmvs,
        absl::Span< const geode::ComponentMeshVertex > removed_line_cmvs,
        geode::index_t nb_block_boundary_cmvs )
    {
        const auto nb_corners = static_cast< geode::index_t >(
            unique_vertex_cmvs.corner_cmvs.size() );
        if( nb_corners != 1 || nb_block_boundary_cmvs != 0
            || removed_line_cmvs.empty() )
        {
            return nb_corners;
        }
        return nb_line_ends_groups(
            brep, block, unique_vertex_cmvs.surface_cmvs, removed_line_cmvs )
            .value_or( nb_corners );
    }

    std::pair< geode::index_t, std::optional< std::string > >
        expected_block_cmvs_and_error( const geode::BRep& brep,
            geode::index_t unique_vertex_id,
            const geode::uuid& block_uuid,
            const geode::internal::VertexCMVsByComponent& unique_vertex_cmvs )
    {
        const auto nb_block_cmvs = count_cmvs(
            unique_vertex_cmvs.block_cmvs, [&block_uuid]( const auto& cmv ) {
                return cmv.component_id.id == block_uuid;
            } );
        const auto& block = brep.block( block_uuid );
        geode::index_t nb_boundary_surface_cmvs{ 0 };
        geode::index_t nb_internal_surface_cmvs{ 0 };
        for( const auto& cmv : unique_vertex_cmvs.surface_cmvs )
        {
            if( brep.is_boundary( brep.surface( cmv.component_id.id ), block ) )
            {
                nb_boundary_surface_cmvs++;
            }
            else if( brep.is_internal(
                         brep.surface( cmv.component_id.id ), block ) )
            {
                nb_internal_surface_cmvs++;
            }
        }
        geode::index_t nb_line_on_boundary_cmvs{ 0 };
        geode::index_t nb_lines_on_several_boundaries{ 0 };
        geode::index_t nb_additional_corners_count{ 0 };
        geode::index_t nb_line_internal_to_internal_surface_cmvs{ 0 };
        geode::index_t nb_free_line_cmvs{ 0 };
        geode::index_t nb_line_boundary_to_several_internal_surfaces_cmvs{ 0 };
        std::vector< geode::ComponentMeshVertex > removed_line_cmvs;
        for( const auto& cmv : unique_vertex_cmvs.line_cmvs )
        {
            const auto& cmv_line = brep.line( cmv.component_id.id );
            if( brep.nb_embedding_blocks( cmv_line ) != 0 )
            {
                continue;
            }
            const auto boundary_count =
                line_on_block_boundary_count( brep, cmv_line, block );
            if( boundary_count > 0 )
            {
                nb_line_on_boundary_cmvs += boundary_count;
                if( boundary_count > 1 )
                {
                    nb_lines_on_several_boundaries++;
                    nb_additional_corners_count += boundary_count - 1;
                }
                continue;
            }
            if( brep.nb_embedding_surfaces( cmv_line ) > 0 )
            {
                for( const auto& incident_surface :
                    brep.embedding_surfaces( cmv_line ) )
                {
                    if( brep.is_internal( incident_surface, block ) )
                    {
                        nb_line_internal_to_internal_surface_cmvs++;
                        removed_line_cmvs.push_back( cmv );
                        break;
                    }
                }
                continue;
            }
            const auto nb_incident_surfaces =
                nb_incident_surfaces_internal_to_block( brep, cmv_line, block );
            if( !nb_incident_surfaces
                || ( nb_incident_surfaces.value() == 0
                     && brep.nb_incidences( cmv_line.id() ) != 0 ) )
            {
                continue;
            }
            if( nb_incident_surfaces.value() == 1 )
            {
                nb_free_line_cmvs++;
                removed_line_cmvs.push_back( cmv );
                continue;
            }
            nb_line_boundary_to_several_internal_surfaces_cmvs++;
            removed_line_cmvs.push_back( cmv );
        }
        // Signed: an invalid topology can give a negative prediction
        std::int64_t predicted_nb_block_cmvs{ 1 + nb_internal_surface_cmvs };
        if( nb_boundary_surface_cmvs > 0 )
        {
            predicted_nb_block_cmvs +=
                static_cast< std::int64_t >( nb_boundary_surface_cmvs ) - 1
                - nb_line_on_boundary_cmvs;
        }
        const geode::index_t nb_line_cmvs_to_remove{
            nb_line_internal_to_internal_surface_cmvs + nb_free_line_cmvs
            + nb_line_boundary_to_several_internal_surfaces_cmvs
        };
        predicted_nb_block_cmvs -= nb_line_cmvs_to_remove;
        if( nb_line_cmvs_to_remove != 0 || nb_line_on_boundary_cmvs != 0 )
        {
            predicted_nb_block_cmvs += nb_corner_line_ends_groups( brep, block,
                unique_vertex_cmvs, removed_line_cmvs,
                nb_boundary_surface_cmvs + nb_line_on_boundary_cmvs );
            predicted_nb_block_cmvs += nb_additional_corners_count / 2;
        }
        const auto nb_block_cmvs_signed =
            static_cast< std::int64_t >( nb_block_cmvs );
        const auto predicted_nb_block_cmvs_index =
            static_cast< geode::index_t >(
                std::max( predicted_nb_block_cmvs, std::int64_t{ 0 } ) );
        if( nb_lines_on_several_boundaries % 2 == 1 )
        {
            /// On one side of a topological non-manifold => 2 cases possible,
            /// depending on wether the topological non-manifold is on the
            /// interior or exterior of the block
            geode::Logger::warning( absl::StrCat(
                "[expected_block_cmvs_and_error] Unique vertex ",
                unique_vertex_id, " at position [",
                brep.block( unique_vertex_cmvs.block_cmvs[0].component_id.id )
                    .mesh()
                    .point( unique_vertex_cmvs.block_cmvs[0].vertex )
                    .string(),
                "] is on a topological non-manifold, which makes the correct "
                "number of block cmvs unsure." ) );
            if( nb_block_cmvs_signed
                == predicted_nb_block_cmvs + nb_lines_on_several_boundaries )
            {
                return { nb_block_cmvs, std::nullopt };
            }
        }
        return { predicted_nb_block_cmvs_index,
            nb_block_cmvs_signed == predicted_nb_block_cmvs
                ? std::nullopt
                : std::make_optional( absl::StrCat( "unique vertex ",
                      unique_vertex_id, " at position [",
                      brep.block(
                              unique_vertex_cmvs.block_cmvs[0].component_id.id )
                          .mesh()
                          .point( unique_vertex_cmvs.block_cmvs[0].vertex )
                          .string(),
                      "] is part of Block ",
                      block.name().value_or( block.id().string() ), " (",
                      block_uuid.string(), "), and has ",
                      unique_vertex_cmvs.corner_cmvs.size(),
                      " cmvs of corners, ", nb_internal_surface_cmvs,
                      " cmvs of surfaces internal to that block, ",
                      nb_line_internal_to_internal_surface_cmvs,
                      " cmvs of lines internal to one surface internal to that "
                      "block, ",
                      nb_free_line_cmvs, " cmvs of free lines, ",
                      nb_line_boundary_to_several_internal_surfaces_cmvs,
                      " cmvs of lines boundary to several internal surfaces, ",
                      nb_boundary_surface_cmvs,
                      " cmvs of surfaces boundary to the block, and ",
                      nb_line_on_boundary_cmvs,
                      " cmvs counted for lines on the boundary, with ",
                      nb_block_cmvs, " Block CMVs (expected ",
                      predicted_nb_block_cmvs, " with valid topology)." ) ) };
    }
} // namespace

namespace geode
{
    namespace internal
    {
        VertexCMVsByComponent vertex_cmvs_by_component(
            const BRep& brep, index_t unique_vertex_id )
        {
            VertexCMVsByComponent result;
            for( const auto& cmv :
                brep.component_mesh_vertices( unique_vertex_id ) )
            {
                if( cmv.component_id.type == Block3D::component_type_static() )
                {
                    result.block_cmvs.push_back( cmv );
                }
                if( cmv.component_id.type
                    == Surface3D::component_type_static() )
                {
                    result.surface_cmvs.push_back( cmv );
                }
                if( cmv.component_id.type == Line3D::component_type_static() )
                {
                    result.line_cmvs.push_back( cmv );
                }
                if( cmv.component_id.type == Corner3D::component_type_static() )
                {
                    result.corner_cmvs.push_back( cmv );
                }
            }
            return result;
        }

        index_t nb_expected_block_cmvs( const BRep& brep,
            index_t unique_vertex_id,
            const geode::uuid& block_uuid,
            const VertexCMVsByComponent& unique_vertex_cmvs )
        {
            return std::get< 0 >( expected_block_cmvs_and_error(
                brep, unique_vertex_id, block_uuid, unique_vertex_cmvs ) );
        }

        std::optional< std::string > wrong_nb_expected_block_cmvs(
            const BRep& brep,
            index_t unique_vertex_id,
            const geode::uuid& block_uuid,
            const VertexCMVsByComponent& unique_vertex_cmvs )
        {
            return std::get< 1 >( expected_block_cmvs_and_error(
                brep, unique_vertex_id, block_uuid, unique_vertex_cmvs ) );
        }
    } // namespace internal
} // namespace geode