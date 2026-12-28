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
#include <geode/inspector/inspection/criterion/adjacency/surface_adjacency.hpp>
#include <geode/inspector/inspection/criterion/colocation/surface_colocation.hpp>
#include <geode/inspector/inspection/criterion/degeneration/surface_degeneration.hpp>
#include <geode/inspector/inspection/criterion/intersections/surface_intersections.hpp>
#include <geode/inspector/inspection/criterion/isolation/surface_isolation.hpp>
#include <geode/inspector/inspection/criterion/manifold/surface_edge_manifold.hpp>
#include <geode/inspector/inspection/criterion/manifold/surface_vertex_manifold.hpp>
#include <geode/inspector/inspection/criterion/negative_elements/surface_negative_elements.hpp>
#include <geode/inspector/inspection/criterion/orientability/surface_orientability.hpp>
#include <geode/inspector/inspection/mixin/add_inspectors.hpp>

namespace geode
{
    /*!
     * Result of the inspection of a SurfaceMesh
     */
    struct opengeode_inspector_inspection_api SurfaceInspectionResult
    {
        /*!
         * InspectionIssues: the polygon edges with a wrong adjacency
         */
        InspectionIssues< PolygonEdge > polygon_edges_with_wrong_adjacency{
            "Adjacencies between polygon edges not tested"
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
         * InspectionIssues: the indices of the degenerated polygons
         */
        InspectionIssues< index_t > degenerated_polygons{
            "Degeneration of polygons not tested"
        };
        /*!
         * InspectionIssues: the non manifold edges (pairs of vertex indices)
         */
        InspectionIssues< std::array< index_t, 2 > > non_manifold_edges{
            "Manifold of edges not tested"
        };
        /*!
         * InspectionIssues: the indices of the non manifold vertices
         */
        InspectionIssues< index_t > non_manifold_vertices{
            "Manifold of vertices not tested"
        };
        /*!
         * InspectionIssues: the pairs of intersecting polygons
         */
        InspectionIssues< std::pair< index_t, index_t > > intersecting_elements{
            "Intersection between mesh elements not tested"
        };
        /*!
         * InspectionIssues: the indices of the polygons with a negative area
         * (always empty for a 3D mesh)
         */
        InspectionIssues< index_t > negative_polygons{
            "Negative polygons not tested"
        };
        /*!
         * InspectionIssues: the loops of polygons which cannot be oriented
         * consistently (lists of polygon indices)
         */
        InspectionIssues< std::vector< index_t > > non_orientable_loops{
            "Orientability of polygons not tested"
        };
        /*!
         * InspectionIssues: the indices of the vertices that are in no polygon
         */
        InspectionIssues< index_t > isolated_vertices{
            "Isolation of vertices not tested"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };
    /*!
     * Complete inspection of a SurfaceMesh: adjacency, colocation,
     * degeneration, manifold property, intersections, negative polygons,
     * orientability and isolation (SurfaceMeshAdjacency, SurfaceMeshColocation,
     * ... whose methods it also has). The edges of the mesh are enabled by the
     * inspections returning edge indices, and disabled again when the inspector
     * is destroyed (if they were not enabled)
     */
    template < index_t dimension >
    class SurfaceMeshInspector : public AddInspectors< SurfaceMesh< dimension >,
                                     SurfaceMeshAdjacency< dimension >,
                                     SurfaceMeshColocation< dimension >,
                                     SurfaceMeshDegeneration< dimension >,
                                     SurfaceMeshEdgeManifold< dimension >,
                                     SurfaceMeshVertexManifold< dimension >,
                                     SurfaceMeshIntersections< dimension >,
                                     SurfaceMeshNegativeElements< dimension >,
                                     SurfaceMeshOrientability< dimension >,
                                     SurfaceMeshIsolation< dimension > >
    {
        OPENGEODE_DISABLE_COPY( SurfaceMeshInspector );

    public:
        /*!
         * Create the inspector of this mesh
         */
        SurfaceMeshInspector( const SurfaceMesh< dimension >& mesh );

        virtual ~SurfaceMeshInspector() = default;

        /*!
         * Return the SurfaceInspectionResult: the result of every inspection of
         * the mesh
         */
        [[nodiscard]] virtual SurfaceInspectionResult inspect_surface() const;
    };
    ALIAS_2D_AND_3D( SurfaceMeshInspector );
} // namespace geode