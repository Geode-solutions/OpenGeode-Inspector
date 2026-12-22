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
    FORWARD_DECLARATION_DIMENSION_CLASS( Surface );
    ALIAS_2D( Surface );
    class Section;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the topology of the Surfaces of a Section,
     * through the unique vertices
     */
    struct
        opengeode_inspector_inspection_api SectionSurfacesTopologyInspectionResult
    {
        /*!
         * InspectionIssues: the uuids of the active Surfaces whose mesh has no
         * vertex or no polygon
         */
        InspectionIssues< uuid > surfaces_not_meshed{
            "Surfaces without mesh (uuids listed)"
        };
        /*!
         * InspectionIssuesMap: the vertices of the Surface meshes that are not
         * linked to a unique vertex, by Surface
         */
        InspectionIssuesMap< index_t > surfaces_not_linked_to_a_unique_vertex{
            "Surfaces containing mesh vertices not linked to unique vertices"
        };
        /*!
         * InspectionIssues: the unique vertices linked to a Surface with
         * invalid internal topology
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_a_surface_with_invalid_embbedings{
                "unique vertices linked to a Surface with invalid "
                "internal topology"
            };
        /*!
         * InspectionIssues: the unique vertices linked to a Line but not on the
         * border of a Surface
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_a_line_but_is_not_on_a_surface_border{
                "unique vertices linked to a Line but not to a Surface border"
            };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };
    /*!
     * Inspection of the topology of the Surfaces of a Section through the
     * unique vertices: a unique vertex shared by two Surfaces is part of a Line
     * which is a boundary of both
     */
    class opengeode_inspector_inspection_api SectionSurfacesTopology
    {
    public:
        /*!
         * Create the inspector of the topology of the Surfaces of this Section
         */
        explicit SectionSurfacesTopology( const Section& section );

        /*!
         * Return true if the unique vertex is a valid Surfaces vertex: a vertex
         * shared by two Surfaces is part of at least one Line which is boundary
         * of both, and, when the Surfaces are meshed, a vertex of an active
         * Line is on the border of the mesh of every active Surface it is
         * linked to
         */
        [[nodiscard]] bool section_vertex_surfaces_topology_is_valid(
            index_t unique_vertex_index ) const;

        /*!
         * Return true if the mesh of the Surface has vertices and polygons
         */
        [[nodiscard]] bool surface_is_meshed( const Surface2D& surface ) const;

        /*!
         * Return true if every vertex of the mesh of the Surface is linked to a
         * unique vertex
         */
        [[nodiscard]] bool surface_vertices_are_associated_to_unique_vertices(
            const Surface2D& surface ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a Surface with invalid embeddings (internal topology),
         * std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_invalid_embedded_surface(
                index_t unique_vertex_index ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a Line but not on the border of a Surface, std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_line_and_not_on_surface_border(
                index_t unique_vertex_index ) const;

        /*!
         * Return the SectionSurfacesTopologyInspectionResult: the Surfaces that
         * are not meshed or not linked to unique vertices, and the unique
         * vertices with an invalid link to a Surface
         */
        [[nodiscard]] SectionSurfacesTopologyInspectionResult
            inspect_surfaces() const;

    private:
        const Section& section_;
    };
} // namespace geode