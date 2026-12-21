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
     * Inspection of the negative polygons (with a negative area, clockwise
     * polygons) of a SurfaceMesh. A polygon of a 3D mesh has no orientation:
     * the inspection of a 3D mesh never finds an issue
     */
    template < index_t dimension >
    class opengeode_inspector_inspection_api SurfaceMeshNegativeElements
    {
        OPENGEODE_DISABLE_COPY( SurfaceMeshNegativeElements );

    public:
        /*!
         * Create the inspector of the negative polygons of this mesh
         */
        explicit SurfaceMeshNegativeElements(
            const SurfaceMesh< dimension >& mesh );

        ~SurfaceMeshNegativeElements();

        /*!
         * Return true if a polygon has a negative area (always false for a 3D
         * mesh)
         */
        [[nodiscard]] bool mesh_has_negative_elements() const;

        /*!
         * Return the InspectionIssues listing the indices of the polygons with
         * a negative area (always empty for a 3D mesh)
         */
        [[nodiscard]] InspectionIssues< index_t > negative_polygons() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
    ALIAS_2D( SurfaceMeshNegativeElements );
} // namespace geode
