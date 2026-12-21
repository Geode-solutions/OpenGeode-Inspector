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

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/criterion/adjacency/solid_adjacency.hpp>
#include <geode/inspector/inspection/criterion/colocation/solid_colocation.hpp>
#include <geode/inspector/inspection/criterion/degeneration/solid_degeneration.hpp>
#include <geode/inspector/inspection/criterion/isolation/solid_isolation.hpp>
#include <geode/inspector/inspection/criterion/manifold/solid_edge_manifold.hpp>
#include <geode/inspector/inspection/criterion/manifold/solid_facet_manifold.hpp>
#include <geode/inspector/inspection/criterion/manifold/solid_vertex_manifold.hpp>
#include <geode/inspector/inspection/criterion/negative_elements/solid_negative_elements.hpp>
#include <geode/inspector/inspection/mixin/add_inspectors.hpp>

namespace geode
{
    /*!
     * Result of the inspection of a SolidMesh
     */
    struct opengeode_inspector_inspection_api SolidInspectionResult
    {
        /*!
         * InspectionIssues: the polyhedron facets with a wrong adjacency
         */
        InspectionIssues< PolyhedronFacet >
            polyhedron_facets_with_wrong_adjacency{
                "Adjacencies of facets not tested"
            };
        /*!
         * InspectionIssues: the groups of colocated vertices
         */
        InspectionIssues< std::vector< index_t > > colocated_points_groups{
            "Colocation of vertices not tested"
        };
        /*!
         * InspectionIssues: the indices of the degenerated edges
         */
        InspectionIssues< index_t > degenerated_edges{
            "Degeneration of edges not tested"
        };
        /*!
         * InspectionIssues: the indices of the degenerated polyhedra
         */
        InspectionIssues< index_t > degenerated_polyhedra{
            "Degeneration of polyhedra not tested"
        };
        /*!
         * InspectionIssues: the indices of the non manifold vertices
         */
        InspectionIssues< index_t > non_manifold_vertices{
            "Manifold of vertices not tested"
        };
        /*!
         * InspectionIssues: the non manifold edges (pairs of vertex indices)
         */
        InspectionIssues< std::array< index_t, 2 > > non_manifold_edges{
            "Manifold of edges not tested"
        };
        /*!
         * InspectionIssues: the non manifold facets (lists of vertex indices)
         */
        InspectionIssues< PolyhedronFacetVertices > non_manifold_facets{
            "Manifold of facets not tested"
        };
        /*!
         * InspectionIssues: the indices of the polyhedra with a negative volume
         */
        InspectionIssues< index_t > negative_polyhedra{
            "Negative polyhedra not tested"
        };
        /*!
         * InspectionIssues: the indices of the vertices that are in no
         * polyhedron
         */
        InspectionIssues< index_t > isolated_vertices{
            "Isolation of vertices not tested"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Complete inspection of a SolidMesh: adjacency, colocation, degeneration,
     * manifold property, negative polyhedra and isolation (SolidMeshAdjacency,
     * SolidMeshColocation, ... whose methods it also has). The edges of the
     * mesh are enabled by the inspections returning edge indices, and disabled
     * again when the inspector is destroyed (if they were not enabled)
     */
    template < index_t dimension >
    class opengeode_inspector_inspection_api SolidMeshInspector
        : public AddInspectors< SolidMesh< dimension >,
              SolidMeshAdjacency< dimension >,
              SolidMeshColocation< dimension >,
              SolidMeshDegeneration< dimension >,
              SolidMeshVertexManifold< dimension >,
              SolidMeshEdgeManifold< dimension >,
              SolidMeshFacetManifold< dimension >,
              SolidMeshNegativeElements< dimension >,
              SolidMeshIsolation< dimension > >
    {
        OPENGEODE_DISABLE_COPY( SolidMeshInspector );
        OPENGEODE_TEMPLATE_ASSERT_3D( dimension );

    public:
        /*!
         * Create the inspector of this mesh
         */
        explicit SolidMeshInspector( const SolidMesh< dimension >& mesh );

        /*!
         * Return the SolidInspectionResult: the result of every inspection of
         * the mesh
         */
        [[nodiscard]] SolidInspectionResult inspect_solid() const;
    };
    ALIAS_3D( SolidMeshInspector );
} // namespace geode