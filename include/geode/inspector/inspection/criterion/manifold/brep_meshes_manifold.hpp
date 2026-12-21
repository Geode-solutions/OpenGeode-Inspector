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

#include <absl/container/flat_hash_map.h>

#include <geode/basic/pimpl.hpp>
#include <geode/basic/uuid.hpp>

#include <geode/mesh/core/solid_mesh.hpp>
#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/representation/core/brep.hpp>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    class BRep;
} // namespace geode

namespace geode
{
    /*!
     * A non manifold edge of a BRep: an edge between two unique vertices which
     * is on several Surfaces without being on their border, or which is the
     * only edge of a Line embedded in Surfaces, whose unique vertices are
     * linked to no other mesh vertex
     */
    struct BRepNonManifoldEdge
    {
        /*!
         * The indices of the two unique vertices of the edge
         */
        std::array< index_t, 2 > edge;
        /*!
         * The uuids of the Surfaces (or of the Line) the edge is on
         */
        std::vector< uuid > component_ids;
    };

    /*!
     * A non manifold facet of a BRep: the unique vertices of a Surface with one
     * polygon, embedded in Blocks, whose unique vertices are linked to no other
     * mesh vertex
     */
    struct BRepNonManifoldFacet
    {
        /*!
         * The indices of the unique vertices of the facet
         */
        PolygonVertices facet;
        /*!
         * The uuids of the components of the facet: the Surface whose single
         * polygon it is
         */
        std::vector< uuid > component_ids;
    };

    /*!
     * Result of the inspection of the manifold property of the meshes of the
     * Surfaces and Blocks of a BRep, and of the BRep itself
     */
    struct opengeode_inspector_inspection_api BRepMeshesManifoldInspectionResult
    {
        /*!
         * InspectionIssuesMap: the non manifold vertices of the meshes, by
         * Surface and Block
         */
        InspectionIssuesMap< index_t > meshes_non_manifold_vertices{
            "non manifold mesh vertices"
        };

        /*!
         * InspectionIssuesMap: the non manifold edges of the meshes (pairs of
         * vertex indices), by Surface and Block
         */
        InspectionIssuesMap< std::array< index_t, 2 > >
            meshes_non_manifold_edges{ "non manifold mesh edges" };

        /*!
         * InspectionIssuesMap: the non manifold facets of the Block meshes
         * (lists of vertex indices), by Block
         */
        InspectionIssuesMap< PolyhedronFacetVertices >
            meshes_non_manifold_facets{ "non manifold mesh facets" };

        /*!
         * InspectionIssues: the non manifold edges of the BRep, between unique
         * vertices
         */
        InspectionIssues< BRepNonManifoldEdge > brep_non_manifold_edges{
            "non manifold model edges"
        };

        /*!
         * InspectionIssues: the non manifold facets of the BRep, between unique
         * vertices
         */
        InspectionIssues< BRepNonManifoldFacet > brep_non_manifold_facets{
            "non manifold model facets"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };
    /*!
     * Inspection of the manifold property of the meshes of the active Surfaces
     * and Blocks of a BRep, and of the BRep itself
     */
    class opengeode_inspector_inspection_api BRepComponentMeshesManifold
    {
        OPENGEODE_DISABLE_COPY( BRepComponentMeshesManifold );

    public:
        /*!
         * Create the inspector of the manifold property of this BRep
         */
        explicit BRepComponentMeshesManifold( const BRep& brep );

        ~BRepComponentMeshesManifold();

        /*!
         * Return the BRepMeshesManifoldInspectionResult: the non manifold
         * vertices, edges and facets of each Surface and Block mesh (as the
         * mesh inspectors find them), and the non manifold edges and facets of
         * the BRep
         */
        [[nodiscard]] BRepMeshesManifoldInspectionResult
            inspect_brep_manifold() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode