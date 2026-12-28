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

#include <vector>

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
     * Inspection of the orientability of a SurfaceMesh: whether its polygons
     * can all be oriented consistently, which is impossible when some of them
     * are connected like a Mobius strip.
     * Two polygons are connected when they are the only ones sharing an edge.
     * The polygon adjacencies are not used, and the polygons with a repeated
     * vertex or with the same vertices as a previous polygon are ignored: the
     * mesh can be inspected before being repaired
     */
    template < index_t dimension >
    class opengeode_inspector_inspection_api SurfaceMeshOrientability
    {
        OPENGEODE_DISABLE_COPY( SurfaceMeshOrientability );

    public:
        /*!
         * Create the inspector of the orientability of this mesh
         */
        explicit SurfaceMeshOrientability(
            const SurfaceMesh< dimension >& mesh );

        ~SurfaceMeshOrientability();

        /*!
         * Return true if the polygons can all be oriented consistently
         */
        [[nodiscard]] bool mesh_is_orientable() const;

        /*!
         * Return the InspectionIssues listing one loop of polygons which cannot
         * be oriented consistently for each non orientable connected part of
         * the mesh, each one given by the indices of its polygons, in the order
         * of the loop
         */
        [[nodiscard]] InspectionIssues< std::vector< index_t > >
            non_orientable_loops() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
    ALIAS_2D_AND_3D( SurfaceMeshOrientability );
} // namespace geode
