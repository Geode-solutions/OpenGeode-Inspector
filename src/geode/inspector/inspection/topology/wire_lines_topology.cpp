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

#include <geode/inspector/inspection/topology/wire_lines_topology.hpp>

#include <geode/mesh/core/edged_curve.hpp>

#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/inspection/topology/internal/corner_line_helpers.hpp>
#include <geode/inspector/inspection/topology/internal/topology_helpers.hpp>

namespace
{
    // Only the Line ends, and the vertices that are not a plain chain vertex
    // (two edges around), carry the topology of a Wire: the other vertices
    // need no unique vertex.
    bool line_vertex_needs_unique_vertex(
        const geode::Line1D& line, geode::index_t vertex )
    {
        return line.mesh().edges_around_vertex( vertex ).size() != 2;
    }
} // namespace

namespace geode
{
    index_t WireLinesTopologyInspectionResult::nb_issues() const
    {
        return lines_not_meshed.nb_issues()
               + lines_not_linked_to_a_unique_vertex.nb_issues()
               + unique_vertices_linked_to_a_single_and_invalid_line.nb_issues()
               + unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner
                     .nb_issues()
               + unique_vertices_linked_to_more_than_two_line_edges.nb_issues();
    }

    std::string WireLinesTopologyInspectionResult::string() const
    {
        std::string message;
        if( lines_not_meshed.nb_issues() != 0 )
        {
            absl::StrAppend( &message, lines_not_meshed.string() );
        }
        if( lines_not_linked_to_a_unique_vertex.nb_issues() != 0 )
        {
            absl::StrAppend(
                &message, lines_not_linked_to_a_unique_vertex.string() );
        }
        if( unique_vertices_linked_to_a_single_and_invalid_line.nb_issues()
            != 0 )
        {
            absl::StrAppend( &message,
                unique_vertices_linked_to_a_single_and_invalid_line.string() );
        }
        if( unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner
                .nb_issues()
            != 0 )
        {
            absl::StrAppend( &message,
                unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner
                    .string() );
        }
        if( unique_vertices_linked_to_more_than_two_line_edges.nb_issues()
            != 0 )
        {
            absl::StrAppend( &message,
                unique_vertices_linked_to_more_than_two_line_edges.string() );
        }
        if( !message.empty() )
        {
            return message;
        }
        return "no issues with Lines topology \n";
    }

    std::string WireLinesTopologyInspectionResult::inspection_type() const
    {
        return "Lines topology inspection";
    }

    WireLinesTopology::WireLinesTopology( const Wire& wire ) : wire_( wire ) {}

    bool WireLinesTopology::wire_lines_topology_is_valid(
        index_t unique_vertex_index ) const
    {
        return !vertex_is_part_of_invalid_single_line( unique_vertex_index )
               && !vertex_has_lines_but_is_not_a_corner( unique_vertex_index )
               && !vertex_is_shared_by_more_than_two_line_edges(
                   unique_vertex_index );
    }

    bool WireLinesTopology::line_is_meshed( const Line1D& line ) const
    {
        const auto& line_mesh = line.mesh();
        return line_mesh.nb_vertices() != 0 && line_mesh.nb_edges() != 0;
    }

    bool WireLinesTopology::line_vertices_are_associated_to_unique_vertices(
        const Line1D& line ) const
    {
        return internal::
            model_component_vertices_are_associated_to_unique_vertices( wire_,
                line.component_id(), line.mesh(), [&line]( index_t vertex ) {
                    return line_vertex_needs_unique_vertex( line, vertex );
                } );
    }

    std::optional< std::string >
        WireLinesTopology::vertex_is_part_of_invalid_single_line(
            index_t unique_vertex_index ) const
    {
        const auto line_uuids = internal::components_uuids(
            wire_, unique_vertex_index, Line1D::component_type_static() );
        if( line_uuids.size() != 1 || !wire_.line( line_uuids[0] ).is_active() )
        {
            return std::nullopt;
        }
        return internal::line_end_not_a_corner_message(
            wire_, unique_vertex_index );
    }

    std::optional< std::string >
        WireLinesTopology::vertex_has_lines_but_is_not_a_corner(
            index_t unique_vertex_index ) const
    {
        return internal::vertex_has_lines_but_is_not_a_corner_message(
            wire_, unique_vertex_index );
    }

    std::optional< std::string >
        WireLinesTopology::vertex_is_shared_by_more_than_two_line_edges(
            index_t unique_vertex_index ) const
    {
        index_t nb_edges{ 0 };
        for( const auto& cmv :
            wire_.component_mesh_vertices( unique_vertex_index ) )
        {
            if( cmv.component_id.type != Line1D::component_type_static()
                || !wire_.line( cmv.component_id.id ).is_active() )
            {
                continue;
            }
            nb_edges += wire_.line( cmv.component_id.id )
                            .mesh()
                            .edges_around_vertex( cmv.vertex )
                            .size();
        }
        if( nb_edges > 2 )
        {
            return absl::StrCat( "unique vertex ", unique_vertex_index,
                " is shared by ", nb_edges,
                " Line edges, but a Wire is a chain: a vertex is shared by at "
                "most two Line edges." );
        }
        return std::nullopt;
    }

    WireLinesTopologyInspectionResult
        WireLinesTopology::inspect_lines_topology() const
    {
        WireLinesTopologyInspectionResult result;
        internal::inspect_lines_meshes(
            wire_, result, []( const Line1D& line, index_t vertex ) {
                return line_vertex_needs_unique_vertex( line, vertex );
            } );
        for( const auto unique_vertex_id : Range{ wire_.nb_unique_vertices() } )
        {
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
            internal::add_unique_vertex_issue(
                result.unique_vertices_linked_to_more_than_two_line_edges,
                unique_vertex_id, [&] {
                    return vertex_is_shared_by_more_than_two_line_edges(
                        unique_vertex_id );
                } );
        }
        return result;
    }
} // namespace geode
