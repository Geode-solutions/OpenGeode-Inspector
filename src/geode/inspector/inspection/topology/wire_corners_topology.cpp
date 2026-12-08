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

#include <geode/inspector/inspection/topology/wire_corners_topology.hpp>

#include <geode/mesh/core/point_set.hpp>

#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/inspection/topology/internal/corner_line_helpers.hpp>

namespace geode
{
    index_t WireCornersTopologyInspectionResult::nb_issues() const
    {
        return corners_not_meshed.nb_issues()
               + corners_not_linked_to_a_unique_vertex.nb_issues()
               + unique_vertices_linked_to_multiple_corners.nb_issues()
               + unique_vertices_linked_to_multiple_internals_corner.nb_issues()
               + unique_vertices_linked_to_not_internal_nor_boundary_corner
                     .nb_issues()
               + unique_vertices_linked_to_not_boundary_line_corner.nb_issues()
               + corners_incident_to_more_than_two_lines.nb_issues();
    }

    std::string WireCornersTopologyInspectionResult::string() const
    {
        std::string message;
        if( corners_not_meshed.nb_issues() != 0 )
        {
            absl::StrAppend( &message, corners_not_meshed.string() );
        }
        if( corners_not_linked_to_a_unique_vertex.nb_issues() != 0 )
        {
            absl::StrAppend(
                &message, corners_not_linked_to_a_unique_vertex.string() );
        }
        if( unique_vertices_linked_to_multiple_corners.nb_issues() != 0 )
        {
            absl::StrAppend(
                &message, unique_vertices_linked_to_multiple_corners.string() );
        }
        if( unique_vertices_linked_to_multiple_internals_corner.nb_issues()
            != 0 )
        {
            absl::StrAppend( &message,
                unique_vertices_linked_to_multiple_internals_corner.string() );
        }
        if( unique_vertices_linked_to_not_internal_nor_boundary_corner
                .nb_issues()
            != 0 )
        {
            absl::StrAppend( &message,
                unique_vertices_linked_to_not_internal_nor_boundary_corner
                    .string() );
        }
        if( unique_vertices_linked_to_not_boundary_line_corner.nb_issues()
            != 0 )
        {
            absl::StrAppend( &message,
                unique_vertices_linked_to_not_boundary_line_corner.string() );
        }
        if( corners_incident_to_more_than_two_lines.nb_issues() != 0 )
        {
            absl::StrAppend(
                &message, corners_incident_to_more_than_two_lines.string() );
        }
        if( !message.empty() )
        {
            return message;
        }
        return "no issues with Corners topology \n";
    }

    std::string WireCornersTopologyInspectionResult::inspection_type() const
    {
        return "Corners topology inspection";
    }

    WireCornersTopology::WireCornersTopology( const Wire& wire ) : wire_( wire )
    {
    }

    bool WireCornersTopology::wire_corner_topology_is_valid(
        index_t unique_vertex_index ) const
    {
        return internal::corner_topology_is_valid( wire_, unique_vertex_index );
    }

    bool WireCornersTopology::corner_is_meshed( const Corner1D& corner ) const
    {
        return corner.mesh().nb_vertices() != 0;
    }

    bool WireCornersTopology::corner_vertices_are_associated_to_unique_vertices(
        const Corner1D& corner ) const
    {
        return internal::
            model_component_vertices_are_associated_to_unique_vertices(
                wire_, corner.component_id(), corner.mesh() );
    }

    std::optional< std::string >
        WireCornersTopology::unique_vertex_has_multiple_corners(
            index_t unique_vertex_index ) const
    {
        return internal::unique_vertex_has_multiple_corners_message(
            wire_, unique_vertex_index );
    }

    std::optional< std::string >
        WireCornersTopology::corner_has_multiple_embeddings(
            index_t unique_vertex_index ) const
    {
        return internal::corner_has_multiple_embeddings_message(
            wire_, unique_vertex_index );
    }

    std::optional< std::string >
        WireCornersTopology::corner_is_not_internal_nor_boundary(
            index_t unique_vertex_index ) const
    {
        return internal::corner_is_not_internal_nor_boundary_message(
            wire_, unique_vertex_index );
    }

    std::optional< std::string >
        WireCornersTopology::corner_is_part_of_line_but_not_boundary(
            index_t unique_vertex_index ) const
    {
        return internal::corner_is_part_of_line_but_not_boundary_message(
            wire_, unique_vertex_index );
    }

    std::optional< std::string >
        WireCornersTopology::corner_is_incident_to_more_than_two_lines(
            const Corner1D& corner ) const
    {
        index_t nb_lines{ 0 };
        for( const auto& line : wire_.incidences( corner ) )
        {
            if( line.is_active() )
            {
                nb_lines++;
            }
        }
        if( nb_lines > 2 )
        {
            return absl::StrCat( "Corner ",
                corner.name().value_or( corner.id().string() ), " (",
                corner.id().string(), ") is incident to ", nb_lines,
                " Lines, but a Wire is a chain: a Corner is incident to at "
                "most two Lines." );
        }
        return std::nullopt;
    }

    WireCornersTopologyInspectionResult
        WireCornersTopology::inspect_corners_topology() const
    {
        WireCornersTopologyInspectionResult result;
        internal::inspect_common_corners_topology( wire_, result );
        for( const auto& corner : wire_.active_corners() )
        {
            if( const auto message =
                    corner_is_incident_to_more_than_two_lines( corner ) )
            {
                result.corners_incident_to_more_than_two_lines.add_issue(
                    corner.id(), message.value() );
            }
        }
        return result;
    }
} // namespace geode
