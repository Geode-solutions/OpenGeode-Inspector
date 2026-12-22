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
    FORWARD_DECLARATION_DIMENSION_CLASS( EdgedCurve );
} // namespace geode

namespace geode
{
    /*!
     * Inspection of the degenerated edges of an EdgedCurve
     */
    template < index_t dimension >
    class opengeode_inspector_inspection_api EdgedCurveDegeneration
    {
        OPENGEODE_DISABLE_COPY( EdgedCurveDegeneration );

    public:
        /*!
         * Create the inspector of the degenerated edges of this mesh
         */
        explicit EdgedCurveDegeneration( const EdgedCurve< dimension >& mesh );

        ~EdgedCurveDegeneration();

        /*!
         * Return true if an edge is degenerated: its length is at most
         * GLOBAL_EPSILON (1e-6)
         */
        [[nodiscard]] bool is_mesh_degenerated() const;

        /*!
         * Return the InspectionIssues listing the indices of the degenerated
         * edges (length at most GLOBAL_EPSILON (1e-6))
         */
        [[nodiscard]] InspectionIssues< index_t > degenerated_edges() const;

        /*!
         * Return the InspectionIssues listing the indices of the edges whose
         * length is at most threshold
         */
        [[nodiscard]] InspectionIssues< index_t > small_edges(
            double threshold ) const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
    ALIAS_1D_AND_2D_AND_3D( EdgedCurveDegeneration );
} // namespace geode
