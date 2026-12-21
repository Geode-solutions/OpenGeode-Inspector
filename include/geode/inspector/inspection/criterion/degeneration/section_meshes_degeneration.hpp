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

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    class Section;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the degenerated elements in the meshes of the
     * Lines and Surfaces of a Section
     */
    struct
        opengeode_inspector_inspection_api SectionMeshesDegenerationInspectionResult
    {
        /*!
         * InspectionIssuesMap: the indices of the degenerated edges, by Line
         * and Surface (edge indices of the mesh)
         */
        InspectionIssuesMap< index_t > degenerated_edges{ "degenerated edges" };
        /*!
         * InspectionIssuesMap: the indices of the degenerated polygons, by
         * Surface
         */
        InspectionIssuesMap< index_t > degenerated_polygons{
            "degenerated polygons"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the degenerated edges and polygons in the meshes of the
     * active Lines and Surfaces of a Section. The edges of the Surface meshes
     * are enabled when an inspection finds small edges in them, and disabled
     * again when the inspector is destroyed (if they were not enabled): do not
     * modify the Section while an inspector exists, and do not inspect or use
     * the same mesh or model from two threads at once
     */
    class opengeode_inspector_inspection_api SectionComponentMeshesDegeneration
    {
        OPENGEODE_DISABLE_COPY( SectionComponentMeshesDegeneration );

    public:
        /*!
         * Create the inspector of the degenerated elements of the meshes of
         * this Section
         */
        explicit SectionComponentMeshesDegeneration( const Section& section );

        ~SectionComponentMeshesDegeneration();

        /*!
         * Return the SectionMeshesDegenerationInspectionResult: the edges and
         * polygons of the meshes that are degenerated (shorter than
         * GLOBAL_EPSILON (1e-6), or with a minimum height of at most
         * GLOBAL_EPSILON (1e-6))
         */
        [[nodiscard]] SectionMeshesDegenerationInspectionResult
            inspect_elements_degeneration() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode