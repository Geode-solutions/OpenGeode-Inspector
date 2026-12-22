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

#include <geode/model/representation/core/section.hpp>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    /*!
     * Result of the inspection of the manifold property of the meshes of the
     * Surfaces of a Section
     */
    struct
        opengeode_inspector_inspection_api SectionMeshesManifoldInspectionResult
    {
        /*!
         * InspectionIssuesMap: the non manifold vertices of the Surface meshes,
         * by Surface
         */
        InspectionIssuesMap< index_t > meshes_non_manifold_vertices{
            "non manifold mesh vertices"
        };
        /*!
         * InspectionIssuesMap: the non manifold edges of the Surface meshes
         * (pairs of vertex indices), by Surface
         */
        InspectionIssuesMap< std::array< index_t, 2 > >
            meshes_non_manifold_edges{ "non manifold mesh edges" };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };
    /*!
     * Inspection of the manifold property of the meshes of the active Surfaces
     * of a Section
     */
    class opengeode_inspector_inspection_api SectionComponentMeshesManifold
    {
        OPENGEODE_DISABLE_COPY( SectionComponentMeshesManifold );

    public:
        /*!
         * Create the inspector of the manifold property of the meshes of this
         * Section
         */
        explicit SectionComponentMeshesManifold( const Section& section );

        ~SectionComponentMeshesManifold();

        /*!
         * Return the SectionMeshesManifoldInspectionResult: the non manifold
         * vertices and edges of each Surface mesh, as SurfaceMeshVertexManifold
         * and SurfaceMeshEdgeManifold find them
         */
        [[nodiscard]] SectionMeshesManifoldInspectionResult
            inspect_section_manifold() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode