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
    FORWARD_DECLARATION_DIMENSION_CLASS( SurfaceMesh );
} // namespace geode

namespace geode
{
    /*!
     * Inspection of the degenerated edges and polygons of a SurfaceMesh. The
     * edges of the mesh are enabled by the inspections returning edge indices,
     * and disabled again when the inspector is destroyed (if they were not
     * enabled): do not modify the mesh while an inspector exists, and do not
     * inspect or use the same mesh or model from two threads at once
     */
    template < index_t dimension >
    class opengeode_inspector_inspection_api SurfaceMeshDegeneration
    {
        OPENGEODE_DISABLE_COPY( SurfaceMeshDegeneration );

    public:
        /*!
         * Create the inspector of the degenerated elements of this mesh
         */
        explicit SurfaceMeshDegeneration(
            const SurfaceMesh< dimension >& mesh );

        ~SurfaceMeshDegeneration();

        /*!
         * Return true if a polygon edge is shorter than GLOBAL_EPSILON (1e-6),
         * or a polygon is degenerated
         */
        [[nodiscard]] bool is_mesh_degenerated() const;

        /*!
         * Return the InspectionIssues listing the indices of the edges of the
         * mesh shorter than threshold (a positive length). The edges of the
         * mesh are enabled, if they are not, when a small edge is found
         */
        [[nodiscard]] InspectionIssues< index_t > small_edges(
            double threshold ) const;

        /*!
         * Return the InspectionIssues listing the indices of the edges shorter
         * than GLOBAL_EPSILON (1e-6), as small_edges
         */
        [[nodiscard]] InspectionIssues< index_t > degenerated_edges() const;

        /*!
         * Return the InspectionIssues listing the indices of the polygons whose
         * minimum height is at most threshold
         */
        [[nodiscard]] InspectionIssues< index_t > small_height_polygons(
            double threshold ) const;

        /*!
         * Return the InspectionIssues listing the indices of the polygons whose
         * minimum height is at most GLOBAL_EPSILON (1e-6)
         */
        [[nodiscard]] InspectionIssues< index_t > degenerated_polygons() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
    ALIAS_2D_AND_3D( SurfaceMeshDegeneration );
} // namespace geode
