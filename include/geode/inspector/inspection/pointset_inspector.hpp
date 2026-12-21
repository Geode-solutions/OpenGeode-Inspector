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
#include <geode/inspector/inspection/criterion/colocation/pointset_colocation.hpp>
#include <geode/inspector/inspection/mixin/add_inspectors.hpp>

namespace geode
{
    /*!
     * Result of the inspection of a PointSet
     */
    struct opengeode_inspector_inspection_api PointSetInspectionResult
    {
        /*!
         * InspectionIssues: the groups of colocated vertices
         */
        InspectionIssues< std::vector< index_t > > colocated_points_groups{
            "Colocation of vertices not tested"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Complete inspection of a PointSet: the colocation of its vertices
     * (PointSetColocation, whose methods it also has)
     */
    template < index_t dimension >
    class PointSetInspector : public AddInspectors< PointSet< dimension >,
                                  PointSetColocation< dimension > >
    {
        OPENGEODE_DISABLE_COPY( PointSetInspector );

    public:
        /*!
         * Create the inspector of this mesh
         */
        explicit PointSetInspector( const PointSet< dimension >& mesh );

        /*!
         * Return the PointSetInspectionResult: the groups of colocated vertices
         */
        [[nodiscard]] PointSetInspectionResult inspect_point_set() const;
    };
    ALIAS_2D_AND_3D( PointSetInspector );
} // namespace geode