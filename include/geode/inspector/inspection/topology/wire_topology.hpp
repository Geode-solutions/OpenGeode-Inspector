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
    /*!
     * Result of the inspection of the topology of a Wire: one result per type
     * of component, the issues of the links between the unique vertices and the
     * component mesh vertices, and the chains of Lines
     */
    struct opengeode_inspector_inspection_api WireTopologyInspectionResult
    {
        /*!
         * WireCornersTopologyInspectionResult: the topology of the Corners
         */
        WireCornersTopologyInspectionResult corners;
        /*!
         * WireLinesTopologyInspectionResult: the topology of the Lines
         */
        WireLinesTopologyInspectionResult lines;
        /*!
         * InspectionIssues: the unique vertices not linked to any component
         * mesh vertex
         */
        InspectionIssues< index_t > unique_vertices_not_linked_to_any_component{
            "unique vertices not linked to Component"
        };
        /*!
         * InspectionIssues: the unique vertices linked to a component mesh
         * vertex that does not exist
         */
        InspectionIssues< index_t > unique_vertices_linked_to_inexistant_cmv{
            "unique vertices linked to inexistant Component mesh vertex"
        };
        /*!
         * InspectionIssues: the unique vertices linked to a component mesh
         * vertex that is linked to another unique vertex
         */
        InspectionIssues< index_t >
            unique_vertices_nonbijectively_linked_to_cmv{
                "unique vertices with non-bijective links to "
                "Component mesh vertex"
            };
        /*!
         * InspectionIssues: the uuids of the Lines that are not in the first
         * chain of Lines (a Wire is a single connected chain); each message
         * names the chain of the Line
         */
        InspectionIssues< uuid > disconnected_chains{
            "Lines disconnected from the first chain of Lines"
        };
        /*!
         * InspectionIssues: the uuids of the first Line of each closed chain of
         * Lines (a Wire must be open)
         */
        InspectionIssues< uuid > closed_chains{
            "Closed chains of Lines (a Wire must be open)"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the topology of a Wire through its unique vertices. It also
     * has the methods of the inspectors of the Corners and Lines
     */
    class opengeode_inspector_inspection_api WireTopologyInspector
        : public WireCornersTopology,
          public WireLinesTopology
    {
        OPENGEODE_DISABLE_COPY( WireTopologyInspector );

    public:
        /*!
         * Create the topology inspector of this Wire
         */
        explicit WireTopologyInspector( const Wire& wire );
        ~WireTopologyInspector();

        /*!
         * Return true if the Wire is topologically valid through its unique
         * vertices: it has unique vertices, the meshed components are linked to
         * unique vertices, the unique vertices are bijectively linked to
         * existing component mesh vertices, the unique vertices are valid
         * Corners and Lines vertices, no active Corner is incident to more than
         * two active Lines, and the Lines form a single connected chain which
         * is open (a closed loop of Lines is not valid). A Corner that is not
         * meshed does not make the Wire invalid, whereas a Line that is not
         * meshed is not connected to the other Lines
         */
        [[nodiscard]] bool wire_topology_is_valid() const;

        /*!
         * Return true if every unique vertex is linked to at least one
         * component mesh vertex, these vertices exist, and each one in an
         * active component is linked back to the same unique vertex
         */
        [[nodiscard]] bool
            wire_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex()
                const;

        /*!
         * Return true if the active Lines of the Wire form at most one
         * connected chain (Lines are connected through the unique vertices they
         * share)
         */
        [[nodiscard]] bool wire_is_connected() const;

        /*!
         * Return true if every chain of active Lines has at least one end, i.e.
         * a unique vertex shared by exactly one Line edge. A chain without such
         * a vertex is closed and a Wire must be open. A Wire without Lines is
         * open
         */
        [[nodiscard]] bool wire_is_open() const;

        /*!
         * Return the WireTopologyInspectionResult. When a unique vertex is
         * linked to a vertex beyond the mesh of its component, a warning is
         * logged and only the issues of the links between unique vertices and
         * component mesh vertices are listed (the inspections of the components
         * are skipped)
         */
        [[nodiscard]] WireTopologyInspectionResult
            inspect_wire_topology() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode
