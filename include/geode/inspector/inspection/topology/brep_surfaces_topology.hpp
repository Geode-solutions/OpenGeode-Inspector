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

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

#include <geode/basic/uuid.hpp>

namespace geode
{
    FORWARD_DECLARATION_DIMENSION_CLASS( Surface );
    ALIAS_3D( Surface );
    class BRep;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the topology of the Surfaces of a BRep,
     * through the unique vertices
     */
    struct
        opengeode_inspector_inspection_api BRepSurfacesTopologyInspectionResult
    {
        /*!
         * InspectionIssues: the uuids of the active Surfaces whose mesh has no
         * vertex or no polygon
         */
        InspectionIssues< uuid > surfaces_not_meshed{
            "Surface without mesh (uuids listed)"
        };
        /*!
         * InspectionIssues: the uuids of the Surfaces embedded in several
         * Blocks
         */
        InspectionIssues< uuid > surfaces_multiply_embedded{
            "Surfaces embedded in several Blocks (uuids listed)"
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
         * InspectionIssues: the unique vertices improperly linked to several
         * Surfaces
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_several_and_invalid_surfaces{
                "unique vertices improperly linked to several Surfaces"
            };
        /*!
         * InspectionIssues: the unique vertices linked to a Line but not on the
         * border of a Surface
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_a_line_but_is_not_on_a_surface_border{
                "unique vertices linked to a Line but not to a Surface border"
            };
        /*!
         * InspectionIssuesMap: the polygons of the Surface meshes with invalid
         * surrounding component facets, by Surface
         */
        InspectionIssuesMap< index_t >
            surface_polygons_with_wrong_component_facets_around{
                "Surface polygons with invalid surrounding facets"
            };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };
    /*!
     * Inspection of the topology of the Surfaces of a BRep through the unique
     * vertices: each Surface is embedded or boundary, and the unique vertices
     * shared by several Surfaces are consistent with the Lines and Blocks
     * around
     */
    class opengeode_inspector_inspection_api BRepSurfacesTopology
    {
    public:
        /*!
         * Create the inspector of the topology of the Surfaces of this BRep
         */
        explicit BRepSurfacesTopology( const BRep& brep );

        /*!
         * Return true if the unique vertex is linked to no active Surface, or
         * if it is a valid Surfaces vertex: no active Surface it is linked to
         * is both boundary of and embedded in the same active Block, and, when
         * the Blocks are meshed, the unique vertex is linked to a vertex of
         * each active Block embedding one of these Surfaces; a vertex shared
         * by several active Surfaces and no Line is part of a Corner internal
         * to each of them, and with a single Line, each of its Corners has as
         * many embeddings, plus boundary or internal relationships between the
         * Line and these Surfaces, as there are Surfaces; a vertex of an
         * active Line boundary of or internal to a Surface is on the border of
         * the Surface mesh
         */
        [[nodiscard]] bool brep_surfaces_topology_is_valid(
            index_t unique_vertex_index ) const;

        /*!
         * Return true if the mesh of the Surface has vertices and polygons
         */
        [[nodiscard]] bool surface_is_meshed( const Surface3D& surface ) const;

        /*!
         * Return true if every vertex of the mesh of the Surface is linked to a
         * unique vertex
         */
        [[nodiscard]] bool surface_vertices_are_associated_to_unique_vertices(
            const Surface3D& surface ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a single Surface with invalid embeddings (internal topology),
         * std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_invalid_embedded_surface(
                index_t unique_vertex_index ) const;

        /*!
         * Return a message describing the problem if the unique vertex is
         * improperly linked to several Surfaces, std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_invalid_multiple_surfaces(
                index_t unique_vertex_index ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a Line but not on the border of a Surface, std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_line_and_not_on_surface_border(
                index_t unique_vertex_index ) const;

        /*!
         * Return a message describing the problem if the polygon of the mesh
         * of the Surface has invalid surrounding facets of Blocks,
         * std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            surface_facet_has_wrong_component_facets_around(
                const Surface3D& line, const index_t facet_index ) const;

        /*!
         * Return the BRepSurfacesTopologyInspectionResult: the Surfaces that
         * are not meshed, not linked to unique vertices or with an invalid
         * status, and the unique vertices with an invalid link to a Surface
         */
        [[nodiscard]] BRepSurfacesTopologyInspectionResult
            inspect_surfaces_topology() const;

    private:
        const BRep& brep_;
    };
} // namespace geode