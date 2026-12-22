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

#pragma once

#include <optional>
#include <string>

#include <geode/basic/uuid.hpp>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    FORWARD_DECLARATION_DIMENSION_CLASS( Line );
    ALIAS_1D( Line );
    class Wire;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the topology of the Lines of a Wire, through
     * the unique vertices
     */
    struct opengeode_inspector_inspection_api WireLinesTopologyInspectionResult
    {
        /*!
         * InspectionIssues: the uuids of the active Lines whose mesh has no
         * vertex or no edge
         */
        InspectionIssues< uuid > lines_not_meshed{
            "Lines without mesh (uuids listed)"
        };
        /*!
         * InspectionIssuesMap: the vertices of the Line meshes that are not
         * linked to a unique vertex, by Line
         */
        InspectionIssuesMap< index_t > lines_not_linked_to_a_unique_vertex{
            "Lines with mesh vertices not linked to a unique vertex"
        };
        /*!
         * InspectionIssues: the unique vertices linked to a single Line which
         * is invalid (an end of the Line that is not a Corner)
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_a_single_and_invalid_line{
                "unique vertices linked to a single invalid Line"
            };
        /*!
         * InspectionIssues: the unique vertices linked to several Lines but not
         * to a Corner
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner{
                "unique vertices linked to multiple Lines but not to a Corner"
            };
        /*!
         * InspectionIssues: the unique vertices shared by more than two Line
         * edges (branching of the Wire)
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_more_than_two_line_edges{
                "unique vertices shared by more than two Line edges"
            };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the topology of the Lines of a Wire through the unique
     * vertices: the ends of a Line and the vertices shared by several Lines are
     * Corners, and a vertex is shared by at most two Line edges
     */
    class opengeode_inspector_inspection_api WireLinesTopology
    {
    public:
        /*!
         * Create the inspector of the topology of the Lines of this Wire
         */
        explicit WireLinesTopology( const Wire& wire );

        /*!
         * Return true if the unique vertex is a valid Lines vertex: a vertex at
         * the end of a single Line or shared by several Lines is a Corner, and
         * it is shared by at most two Line edges
         */
        [[nodiscard]] bool wire_lines_topology_is_valid(
            index_t unique_vertex_index ) const;

        /*!
         * Return true if the mesh of the Line has vertices and edges
         */
        [[nodiscard]] bool line_is_meshed( const Line1D& line ) const;

        /*!
         * Return true if every vertex of the mesh of the Line is linked to a
         * unique vertex
         */
        [[nodiscard]] bool line_vertices_are_associated_to_unique_vertices(
            const Line1D& line ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a single Line and is an end of this Line without being a Corner,
         * std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_invalid_single_line(
                index_t unique_vertex_index ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of several Lines but is not a Corner, std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            vertex_has_lines_but_is_not_a_corner(
                index_t unique_vertex_index ) const;

        /*!
         * Return a message describing the problem if the unique vertex is
         * shared by more than two edges of the active Lines (the Wire
         * branches), std::nullopt otherwise.
         *
         * A Wire is a linear chain: a unique vertex cannot be shared by more
         * than two Line edges (over all the Lines it belongs to).
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_shared_by_more_than_two_line_edges(
                index_t unique_vertex_index ) const;

        /*!
         * Return the WireLinesTopologyInspectionResult: the Lines that are not
         * meshed or not linked to unique vertices, and the unique vertices with
         * an invalid link to a Line
         */
        [[nodiscard]] WireLinesTopologyInspectionResult
            inspect_lines_topology() const;

    private:
        const Wire& wire_;
    };
} // namespace geode
