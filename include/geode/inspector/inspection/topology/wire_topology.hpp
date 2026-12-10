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
#include <geode/inspector/inspection/topology/wire_corners_topology.hpp>
#include <geode/inspector/inspection/topology/wire_lines_topology.hpp>

namespace geode
{
    class Wire;
} // namespace geode

namespace geode
{
    struct opengeode_inspector_inspection_api WireTopologyInspectionResult
    {
        WireCornersTopologyInspectionResult corners;
        WireLinesTopologyInspectionResult lines;
        InspectionIssues< index_t > unique_vertices_not_linked_to_any_component{
            "unique vertices not linked to Component"
        };
        InspectionIssues< index_t > unique_vertices_linked_to_inexistant_cmv{
            "unique vertices linked to inexistant Component mesh vertex"
        };
        InspectionIssues< index_t >
            unique_vertices_nonbijectively_linked_to_cmv{
                "unique vertices with non-bijective links to "
                "Component mesh vertex"
            };
        InspectionIssues< uuid > disconnected_chains{
            "Lines disconnected from the first chain of Lines"
        };
        InspectionIssues< uuid > closed_chains{
            "Closed chains of Lines (a Wire must be open)"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Class for inspecting the topology of a Wire model through the unique
     * vertices
     */
    class opengeode_inspector_inspection_api WireTopologyInspector
        : public WireCornersTopology,
          public WireLinesTopology
    {
        OPENGEODE_DISABLE_COPY( WireTopologyInspector );

    public:
        explicit WireTopologyInspector( const Wire& wire );
        ~WireTopologyInspector();

        /*!
         * Checks if the wire is topologically valid through the unique
         * vertices, that no Corner is incident to more than two Lines, and
         * that the Lines form a single connected chain which is open (a Wire
         * must be open, a closed loop of Lines is not valid).
         */
        [[nodiscard]] bool wire_topology_is_valid() const;

        [[nodiscard]] bool
            wire_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex()
                const;

        /*!
         * Checks that the Lines of the Wire form a single connected chain
         * (Lines are connected through shared unique vertices).
         */
        [[nodiscard]] bool wire_is_connected() const;

        /*!
         * Checks that the Wire is open: every chain of Lines has at least one
         * end, i.e. a unique vertex shared by exactly one Line edge over all
         * the active Lines. A chain without such a vertex is closed. A Wire
         * without Lines is open.
         */
        [[nodiscard]] bool wire_is_open() const;

        [[nodiscard]] WireTopologyInspectionResult
            inspect_wire_topology() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode
