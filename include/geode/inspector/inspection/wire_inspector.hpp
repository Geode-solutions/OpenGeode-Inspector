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
#include <geode/inspector/inspection/criterion/wire_meshes_inspector.hpp>
#include <geode/inspector/inspection/mixin/add_inspectors.hpp>
#include <geode/inspector/inspection/topology/wire_topology.hpp>

namespace geode
{
    /*!
     * Result of the inspection of a Wire: the inspection of its meshes and of
     * its topology
     */
    struct opengeode_inspector_inspection_api WireInspectionResult
    {
        /*!
         * WireMeshesInspectionResult: the inspection of the meshes
         */
        WireMeshesInspectionResult meshes;
        /*!
         * WireTopologyInspectionResult: the inspection of the topology
         */
        WireTopologyInspectionResult topology;

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };
    /*!
     * Complete inspection of a Wire: the inspection of its meshes
     * (WireMeshesInspector) and of its topology (WireTopologyInspector), whose
     * methods it also has
     */
    class opengeode_inspector_inspection_api WireInspector
        : public AddInspectors< Wire,
              WireMeshesInspector,
              WireTopologyInspector >
    {
        OPENGEODE_DISABLE_COPY( WireInspector );

    public:
        /*!
         * Create the inspector of this Wire
         */
        explicit WireInspector( const Wire& wire );

        /*!
         * Return the WireInspectionResult: the inspection of the meshes and of
         * the topology of the Wire
         */
        [[nodiscard]] WireInspectionResult inspect_wire() const;
    };
} // namespace geode
