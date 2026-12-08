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
    struct opengeode_inspector_inspection_api WireLinesTopologyInspectionResult
    {
        InspectionIssues< uuid > lines_not_meshed{
            "Lines without mesh (uuids listed)"
        };
        InspectionIssuesMap< index_t > lines_not_linked_to_a_unique_vertex{
            "Lines with mesh vertices not linked to a unique vertex"
        };
        InspectionIssues< index_t >
            unique_vertices_linked_to_a_single_and_invalid_line{
                "unique vertices linked to a single invalid Line"
            };
        InspectionIssues< index_t >
            unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner{
                "unique vertices linked to multiple Lines but not to a Corner"
            };
        InspectionIssues< index_t >
            unique_vertices_linked_to_more_than_two_line_edges{
                "unique vertices shared by more than two Line edges"
            };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Class for inspecting the topology of a Wire model lines through
     * their unique vertices
     */
    class opengeode_inspector_inspection_api WireLinesTopology
    {
    public:
        explicit WireLinesTopology( const Wire& wire );

        /*!
         * Checks if the wire unique vertices are parts of valid lines,
         * i.e. verify:
         * If the vertex is an end of a line, it is also a corner.
         * If the vertex is part of multiple lines, it is also a corner.
         * The vertex is not shared by more than two Line edges.
         * The Line vertices with exactly two edges around them (inside the
         * chain) are not required to be linked to a unique vertex.
         */
        [[nodiscard]] bool wire_lines_topology_is_valid(
            index_t unique_vertex_index ) const;

        [[nodiscard]] bool line_is_meshed( const Line1D& line ) const;

        [[nodiscard]] bool line_vertices_are_associated_to_unique_vertices(
            const Line1D& line ) const;

        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_invalid_single_line(
                index_t unique_vertex_index ) const;

        [[nodiscard]] std::optional< std::string >
            vertex_has_lines_but_is_not_a_corner(
                index_t unique_vertex_index ) const;

        /*!
         * A Wire is a linear chain: a unique vertex cannot be shared by more
         * than two Line edges (over all the Lines it belongs to).
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_shared_by_more_than_two_line_edges(
                index_t unique_vertex_index ) const;

        [[nodiscard]] WireLinesTopologyInspectionResult
            inspect_lines_topology() const;

    private:
        const Wire& wire_;
    };
} // namespace geode
