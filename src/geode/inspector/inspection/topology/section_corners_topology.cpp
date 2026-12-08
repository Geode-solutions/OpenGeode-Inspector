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

#include <optional>

#include <geode/inspector/inspection/topology/internal/corner_line_helpers.hpp>
#include <geode/inspector/inspection/topology/internal/topology_helpers.hpp>
#include <geode/inspector/inspection/topology/section_corners_topology.hpp>

#include <geode/mesh/core/point_set.hpp>

#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/representation/core/section.hpp>

namespace geode
{
    index_t SectionCornersTopologyInspectionResult::nb_issues() const
    {
        return corners_not_meshed.nb_issues()
               + corners_not_linked_to_a_unique_vertex.nb_issues()
               + unique_vertices_linked_to_multiple_corners.nb_issues()
               + unique_vertices_linked_to_multiple_internals_corner.nb_issues()
               + unique_vertices_linked_to_not_internal_nor_boundary_corner
                     .nb_issues()
               + unique_vertices_linked_to_not_boundary_line_corner.nb_issues();
    }

    std::string SectionCornersTopologyInspectionResult::string() const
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
        if( !message.empty() )
        {
            return message;
        }
        return "no issues with Corners topology \n";
    }

    std::string SectionCornersTopologyInspectionResult::inspection_type() const
    {
        return "Corners topology inspection";
    }

    SectionCornersTopology::SectionCornersTopology( const Section& section )
        : section_( section )
    {
    }

    bool SectionCornersTopology::section_corner_topology_is_valid(
        index_t unique_vertex_index ) const
    {
        return internal::corner_topology_is_valid(
            section_, unique_vertex_index );
    }

    bool SectionCornersTopology::corner_is_meshed(
        const Corner2D& corner ) const
    {
        return corner.mesh().nb_vertices() != 0;
    }

    bool SectionCornersTopology::
        corner_vertices_are_associated_to_unique_vertices(
            const Corner2D& corner ) const
    {
        return internal::
            model_component_vertices_are_associated_to_unique_vertices(
                section_, corner.component_id(), corner.mesh() );
    }

    std::optional< std::string >
        SectionCornersTopology::unique_vertex_has_multiple_corners(
            index_t unique_vertex_index ) const
    {
        return internal::unique_vertex_has_multiple_corners_message(
            section_, unique_vertex_index );
    }

    std::optional< std::string >
        SectionCornersTopology::corner_has_multiple_embeddings(
            index_t unique_vertex_index ) const
    {
        return internal::corner_has_multiple_embeddings_message(
            section_, unique_vertex_index );
    }

    std::optional< std::string >
        SectionCornersTopology::corner_is_not_internal_nor_boundary(
            index_t unique_vertex_index ) const
    {
        return internal::corner_is_not_internal_nor_boundary_message(
            section_, unique_vertex_index );
    }

    std::optional< std::string >
        SectionCornersTopology::corner_is_part_of_line_but_not_boundary(
            index_t unique_vertex_index ) const
    {
        return internal::corner_is_part_of_line_but_not_boundary_message(
            section_, unique_vertex_index );
    }

    SectionCornersTopologyInspectionResult
        SectionCornersTopology::inspect_corners_topology() const
    {
        SectionCornersTopologyInspectionResult result;
        internal::inspect_common_corners_topology( section_, result );
        return result;
    }

} // namespace geode
