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

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    class BRep;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the adjacencies in the meshes of the Surfaces
     * and Blocks of a BRep
     */
    struct
        opengeode_inspector_inspection_api BRepMeshesAdjacencyInspectionResult
    {
        /*!
         * InspectionIssuesMap: the polygon edges with a wrong adjacency, by
         * Surface
         */
        InspectionIssuesMap< PolygonEdge >
            surfaces_edges_with_wrong_adjacencies{
                "polygon edges adjacencies"
            };
        /*!
         * InspectionIssuesMap: the polyhedron facets with a wrong adjacency, by
         * Block
         */
        InspectionIssuesMap< PolyhedronFacet >
            blocks_facets_with_wrong_adjacencies{
                "polyhedron facets adjacencies"
            };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the adjacencies between the elements of the meshes of the
     * Surfaces (polygon edges) and of the Blocks (polyhedron facets) of a BRep
     */
    class opengeode_inspector_inspection_api BRepComponentMeshesAdjacency
    {
        OPENGEODE_DISABLE_COPY( BRepComponentMeshesAdjacency );

    public:
        /*!
         * Create the inspector of the adjacencies of the meshes of this BRep
         */
        explicit BRepComponentMeshesAdjacency( const BRep& model );

        ~BRepComponentMeshesAdjacency();

        /*!
         * Return the BRepMeshesAdjacencyInspectionResult for the active
         * Surfaces and Blocks: the wrong adjacencies of their meshes (as
         * SurfaceMeshAdjacency and SolidMeshAdjacency find them), the polygon
         * edges on the border of a Surface that are not part of a Line of the
         * model, and the polyhedron facets on the border of a Block that are
         * not a polygon of a Surface
         */
        [[nodiscard]] BRepMeshesAdjacencyInspectionResult
            inspect_brep_meshes_adjacencies() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode