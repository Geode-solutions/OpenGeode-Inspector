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

#include <geode/basic/pimpl.hpp>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    FORWARD_DECLARATION_DIMENSION_CLASS( SolidMesh );
} // namespace geode

namespace geode
{
    /*!
     * Inspection of the manifold property of the vertices of a SolidMesh
     */
    template < index_t dimension >
    class opengeode_inspector_inspection_api SolidMeshVertexManifold
    {
        OPENGEODE_DISABLE_COPY( SolidMeshVertexManifold );
        OPENGEODE_TEMPLATE_ASSERT_3D( dimension );

    public:
        /*!
         * Create the inspector of the manifold property of this mesh
         */
        explicit SolidMeshVertexManifold( const SolidMesh< dimension >& mesh );

        ~SolidMeshVertexManifold();

        /*!
         * Return true if every vertex is manifold: every polyhedron containing
         * it is reached from the first one through the adjacencies of the
         * facets containing the vertex
         */
        [[nodiscard]] bool mesh_vertices_are_manifold() const;

        /*!
         * Return the InspectionIssues listing the indices of the non manifold
         * vertices (see mesh_vertices_are_manifold)
         */
        [[nodiscard]] InspectionIssues< index_t > non_manifold_vertices() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
    ALIAS_3D( SolidMeshVertexManifold );
} // namespace geode