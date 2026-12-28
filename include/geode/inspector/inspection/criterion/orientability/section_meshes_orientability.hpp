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

#include <string>
#include <vector>

#include <geode/basic/pimpl.hpp>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    class Section;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the orientability of the meshes of the
     * Surfaces of a Section
     */
    struct
        opengeode_inspector_inspection_api SectionMeshesOrientabilityInspectionResult
    {
        /*!
         * InspectionIssuesMap: the loops of polygons which cannot be oriented
         * consistently (lists of polygon indices), by Surface
         */
        InspectionIssuesMap< std::vector< index_t > > non_orientable_loops{
            "non orientable polygons"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the orientability of the meshes of the active Surfaces of a
     * Section
     */
    class opengeode_inspector_inspection_api SectionComponentMeshesOrientability
    {
        OPENGEODE_DISABLE_COPY( SectionComponentMeshesOrientability );

    public:
        /*!
         * Create the inspector of the orientability of the Surfaces of this
         * Section
         */
        explicit SectionComponentMeshesOrientability( const Section& section );

        ~SectionComponentMeshesOrientability();

        /*!
         * Return the SectionMeshesOrientabilityInspectionResult: the loops of
         * polygons which cannot be oriented consistently in each Surface, as
         * SurfaceMeshOrientability finds them
         */
        [[nodiscard]] SectionMeshesOrientabilityInspectionResult
            inspect_orientability() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode
