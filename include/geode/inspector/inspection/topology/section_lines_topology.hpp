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

#include <geode/basic/uuid.hpp>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    FORWARD_DECLARATION_DIMENSION_CLASS( Line );
    ALIAS_2D( Line );
    class Section;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the topology of the Lines of a Section,
     * through the unique vertices
     */
    struct
        opengeode_inspector_inspection_api SectionLinesTopologyInspectionResult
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
         * InspectionIssues: the unique vertices linked to a Line incorrectly
         * linked to a Surface
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_line_with_wrong_relationship_to_surface{
                "unique vertices linked to a Line incorrectly linked to a "
                "surface"
            };
        /*!
         * InspectionIssues: the unique vertices linked to a Line with invalid
         * internal topology
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_a_line_with_invalid_embeddings{
                "unique vertices linked to a Line with invalid "
                "internal topology"
            };
        /*!
         * InspectionIssues: the unique vertices linked to a single Line which
         * is invalid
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

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };
    /*!
     * Inspection of the topology of the Lines of a Section through the unique
     * vertices: each Line is internal or boundary, the ends of a Line and the
     * vertices shared by several Lines are Corners
     */
    class opengeode_inspector_inspection_api SectionLinesTopology
    {
    public:
        /*!
         * Create the inspector of the topology of the Lines of this Section
         */
        explicit SectionLinesTopology( const Section& section );

        /*!
         * Return true if the unique vertex is a valid Lines vertex: each Line
         * it is linked to is internal or boundary, a vertex of a single Line is
         * consistent with the Surfaces around, and a vertex at the end of a
         * Line or shared by several Lines is a Corner.
         *
         * In detail: each Line is either internal or boundary, and an internal
         * Line is internal to only one object and is not boundary. If the
         * vertex is part of only one Line, it is in at most two Surfaces, and
         * the Line is either internal to a Surface (the vertex being in exactly
         * one Surface) or a boundary of every Surface the vertex is in. A
         * vertex at an end of a Line, or part of several Lines, is a Corner.
         */
        [[nodiscard]] bool section_lines_topology_is_valid(
            index_t unique_vertex_index ) const;

        /*!
         * Return true if the mesh of the Line has vertices and edges
         */
        [[nodiscard]] bool line_is_meshed( const Line2D& line ) const;

        /*!
         * Return true if every vertex of the mesh of the Line is linked to a
         * unique vertex
         */
        [[nodiscard]] bool line_vertices_are_associated_to_unique_vertices(
            const Line2D& line ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a Line with an incorrect relationship (internal or boundary) to a
         * Surface the vertex is in, std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_line_with_wrong_relationships_to_surface(
                const index_t unique_vertex_index ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a Line with invalid embeddings (internal topology), std::nullopt
         * otherwise
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_invalid_embedded_line(
                const index_t unique_vertex_index ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a single Line which is invalid with respect to the Surfaces it is
         * in, std::nullopt otherwise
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
         * Return the SectionLinesTopologyInspectionResult: the Lines that are
         * not meshed or not linked to unique vertices, and the unique vertices
         * with an invalid link to a Line
         */
        [[nodiscard]] SectionLinesTopologyInspectionResult
            inspect_lines_topology() const;

    private:
        const Section& section_;
    };
} // namespace geode