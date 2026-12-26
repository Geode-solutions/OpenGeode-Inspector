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
    ALIAS_3D( Line );
    struct ComponentMeshVertex;
    class BRep;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the topology of the Lines of a BRep, through
     * the unique vertices
     */
    struct opengeode_inspector_inspection_api BRepLinesTopologyInspectionResult
    {
        /*!
         * InspectionIssues: the uuids of the active Lines whose mesh has no
         * vertex or no edge
         */
        InspectionIssues< uuid > lines_not_meshed{
            "Lines without mesh (uuids listed)"
        };
        /*!
         * InspectionIssues: the uuids of the Lines that are neither embedded
         * nor incident to another component
         */
        InspectionIssues< uuid > lines_not_embedded_nor_incident{
            "Lines neither embedded nor incident (uuids listed)"
        };
        /*!
         * InspectionIssues: the uuids of the Lines embedded in several
         * components including a Block
         */
        InspectionIssues< uuid > lines_multiply_embedded{
            "Lines embedded in several components including a Block (uuids "
            "listed)"
        };
        /*!
         * InspectionIssues: the unique vertices linked to a Line with an
         * incorrect relationship to a Surface
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_line_with_wrong_relationship_to_surface{
                "unique vertices linked to a Line with an incorrect "
                "relationship to a Surface"
            };
        /*!
         * InspectionIssuesMap: the vertices of the Line meshes that are not
         * linked to a unique vertex, by Line
         */
        InspectionIssuesMap< index_t > lines_not_linked_to_a_unique_vertex{
            "Lines with mesh vertices not linked to a unique vertex"
        };
        /*!
         * InspectionIssues: the unique vertices linked to a Line with invalid
         * internal topology
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_a_line_with_invalid_embeddings{
                "unique vertices linked to a Line with invalid internal "
                "topology"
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
        /*!
         * InspectionIssuesMap: the edges of the Line meshes with incorrect
         * surrounding component edges, by Line
         */
        InspectionIssuesMap< index_t >
            line_edges_with_wrong_component_edges_around{
                "Line edges with incorrect surrounding component edges"
            };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };
    /*!
     * Inspection of the topology of the Lines of a BRep through the unique
     * vertices: each Line is embedded or incident to other components, the ends
     * of a Line and the vertices shared by several Lines are Corners
     */
    class opengeode_inspector_inspection_api BRepLinesTopology
    {
    public:
        /*!
         * Create the inspector of the topology of the Lines of this BRep
         */
        explicit BRepLinesTopology( const BRep& brep );

        /*!
         * Return true if the unique vertex is linked to no active Line, or if
         * it is a valid Lines vertex: no Line it is linked to is both boundary
         * of and internal to a component, a vertex of a single Line is
         * consistent with the Surfaces and Blocks around, and a vertex at the
         * end of a Line or shared by several Lines is a Corner.
         *
         * In detail: if the vertex is part of only one Line, this Line is
         * either internal to a Surface, internal to a Block, or a boundary of
         * several Surfaces, and any other Surface the vertex is in has a Corner
         * internal to it on this vertex; a vertex at an end of a Line, or part
         * of several Lines, is a Corner.
         */
        [[nodiscard]] bool brep_lines_topology_is_valid(
            index_t unique_vertex_index ) const;

        /*!
         * Return true if the mesh of the Line has vertices and edges
         */
        [[nodiscard]] bool line_is_meshed( const Line3D& line ) const;

        /*!
         * Return true if every vertex of the mesh of the Line is linked to a
         * unique vertex
         */
        [[nodiscard]] bool line_vertices_are_associated_to_unique_vertices(
            const Line3D& line ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a Line with an incorrect relationship (internal or boundary) to a
         * Surface the vertex is in, std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_line_with_wrong_relationships_to_surface(
                index_t unique_vertex_index ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a Line which is both boundary and embedded in a component, or
         * embedded in a component whose mesh vertices the unique vertex is not
         * linked to, std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_invalid_embedded_line(
                index_t unique_vertex_index ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a single Line which is invalid with respect to the Surfaces and
         * Blocks it is in, std::nullopt otherwise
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
         * Return a message describing the problem if the edge of the mesh of
         * the Line has an incorrect number of edges of a Surface around it
         * (one for a boundary Surface, two for an embedding Surface), or is in
         * common with a Surface it is neither boundary of nor internal to,
         * std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            line_edge_has_wrong_component_edges_around(
                const Line3D& line, const index_t edge_index ) const;

        /*!
         * Return the BRepLinesTopologyInspectionResult: the Lines that are not
         * meshed, not linked to unique vertices or with an invalid status, and
         * the unique vertices with an invalid link to a Line
         */
        [[nodiscard]] BRepLinesTopologyInspectionResult
            inspect_lines_topology() const;

    private:
        const BRep& brep_;
    };
} // namespace geode