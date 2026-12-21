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
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    class Wire;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the branching vertices in the meshes of the
     * Lines of a Wire
     */
    struct
        opengeode_inspector_inspection_api WireMeshesBranchingInspectionResult
    {
        /*!
         * InspectionIssuesMap: the indices of the vertices with more than two
         * edges around them, by Line (vertex indices of the mesh)
         */
        InspectionIssuesMap< index_t > branching_vertices{
            "branching vertices"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the branching vertices (in more than two edges) in the
     * meshes of the active Lines of a Wire
     */
    class opengeode_inspector_inspection_api WireComponentMeshesBranching
    {
        OPENGEODE_DISABLE_COPY( WireComponentMeshesBranching );

    public:
        /*!
         * Create the inspector of the branching vertices of the meshes of this
         * Wire
         */
        explicit WireComponentMeshesBranching( const Wire& wire );

        /*!
         * Return the WireMeshesBranchingInspectionResult: the vertices of the
         * Line meshes that are in more than two edges
         */
        [[nodiscard]] WireMeshesBranchingInspectionResult
            inspect_branching_vertices() const;

    private:
        const Wire& wire_;
    };
} // namespace geode
