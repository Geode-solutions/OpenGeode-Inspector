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

#include "../../docstrings.hpp"
#include "component_remark.hpp"
#include <geode/bindings/python/doc.hpp>

#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/inspection/topology/wire_topology.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_wire_topology_inspector( pybind11::module& module )
    {
        auto corners_result =
            define_inspection_result< WireCornersTopologyInspectionResult >(
                module, "WireCornersTopologyInspectionResult",
                DOC( WireCornersTopologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult, corners_not_meshed,
            DOC( WireCornersTopologyInspectionResult, corners_not_meshed ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult,
            corners_not_linked_to_a_unique_vertex,
            DOC( WireCornersTopologyInspectionResult,
                corners_not_linked_to_a_unique_vertex ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult,
            unique_vertices_linked_to_multiple_corners,
            DOC( WireCornersTopologyInspectionResult,
                unique_vertices_linked_to_multiple_corners ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult,
            unique_vertices_linked_to_multiple_internals_corner,
            DOC( WireCornersTopologyInspectionResult,
                unique_vertices_linked_to_multiple_internals_corner ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult,
            unique_vertices_linked_to_not_internal_nor_boundary_corner,
            DOC( WireCornersTopologyInspectionResult,
                unique_vertices_linked_to_not_internal_nor_boundary_corner ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult,
            unique_vertices_linked_to_not_boundary_line_corner,
            DOC( WireCornersTopologyInspectionResult,
                unique_vertices_linked_to_not_boundary_line_corner ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult,
            corners_incident_to_more_than_two_lines,
            DOC( WireCornersTopologyInspectionResult,
                corners_incident_to_more_than_two_lines ) );

        auto lines_result =
            define_inspection_result< WireLinesTopologyInspectionResult >(
                module, "WireLinesTopologyInspectionResult",
                DOC( WireLinesTopologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            WireLinesTopologyInspectionResult, lines_not_meshed,
            DOC( WireLinesTopologyInspectionResult, lines_not_meshed ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            WireLinesTopologyInspectionResult,
            lines_not_linked_to_a_unique_vertex,
            DOC( WireLinesTopologyInspectionResult,
                lines_not_linked_to_a_unique_vertex ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            WireLinesTopologyInspectionResult,
            unique_vertices_linked_to_a_single_and_invalid_line,
            DOC( WireLinesTopologyInspectionResult,
                unique_vertices_linked_to_a_single_and_invalid_line ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            WireLinesTopologyInspectionResult,
            unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner,
            DOC( WireLinesTopologyInspectionResult,
                unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            WireLinesTopologyInspectionResult,
            unique_vertices_linked_to_more_than_two_line_edges,
            DOC( WireLinesTopologyInspectionResult,
                unique_vertices_linked_to_more_than_two_line_edges ) );

        auto topology_result =
            define_inspection_result< WireTopologyInspectionResult >( module,
                "WireTopologyInspectionResult",
                DOC( WireTopologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            corners, DOC( WireTopologyInspectionResult, corners ) );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            lines, DOC( WireTopologyInspectionResult, lines ) );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            unique_vertices_not_linked_to_any_component,
            DOC( WireTopologyInspectionResult,
                unique_vertices_not_linked_to_any_component ) );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            unique_vertices_linked_to_inexistant_cmv,
            DOC( WireTopologyInspectionResult,
                unique_vertices_linked_to_inexistant_cmv ) );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            unique_vertices_nonbijectively_linked_to_cmv,
            DOC( WireTopologyInspectionResult,
                unique_vertices_nonbijectively_linked_to_cmv ) );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            disconnected_chains,
            DOC( WireTopologyInspectionResult, disconnected_chains ) );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            closed_chains, DOC( WireTopologyInspectionResult, closed_chains ) );

        pybind11::class_< WireCornersTopology >( module, "WireCornersTopology",
            pybind11::dynamic_attr(), DOC( WireCornersTopology ) )
            .def( pybind11::init< const Wire& >(), pybind11::arg( "wire" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(),
                DOC( WireCornersTopology,
                    WireCornersTopology ) ". The inspector keeps the Wire "
                                          "alive" )
            .def( "inspect_corners_topology",
                &WireCornersTopology::inspect_corners_topology, ReleaseGil(),
                DOC( WireCornersTopology, inspect_corners_topology ) )
            .def( "wire_corner_topology_is_valid",
                checked_unique_vertex< WireCornersTopology >(
                    "wire_corner_topology_is_valid",
                    &WireCornersTopology::wire_corner_topology_is_valid ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( WireCornersTopology, wire_corner_topology_is_valid ) )
            .def( "corner_is_meshed",
                checked_component< WireCornersTopology >( "corner_is_meshed",
                    &WireCornersTopology::corner_is_meshed ),
                pybind11::arg( "corner" ),
                DOC( WireCornersTopology, corner_is_meshed )
                    INSPECTED_COMPONENT_REMARK( "Corner" ) )
            .def( "corner_vertices_are_associated_to_unique_vertices",
                checked_component< WireCornersTopology >(
                    "corner_vertices_are_associated_to_unique_vertices",
                    &WireCornersTopology::
                        corner_vertices_are_associated_to_unique_vertices ),
                pybind11::arg( "corner" ),
                DOC( WireCornersTopology,
                    corner_vertices_are_associated_to_unique_vertices )
                    INSPECTED_COMPONENT_REMARK( "Corner" ) )
            .def( "unique_vertex_has_multiple_corners",
                checked_unique_vertex< WireCornersTopology >(
                    "unique_vertex_has_multiple_corners",
                    &WireCornersTopology::unique_vertex_has_multiple_corners ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( WireCornersTopology, unique_vertex_has_multiple_corners ) )
            .def( "corner_has_multiple_embeddings",
                checked_unique_vertex< WireCornersTopology >(
                    "corner_has_multiple_embeddings",
                    &WireCornersTopology::corner_has_multiple_embeddings ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( WireCornersTopology, corner_has_multiple_embeddings ) )
            .def( "corner_is_not_internal_nor_boundary",
                checked_unique_vertex< WireCornersTopology >(
                    "corner_is_not_internal_nor_boundary",
                    &WireCornersTopology::corner_is_not_internal_nor_boundary ),
                pybind11::arg( "unique_vertex_index" ),
                DOC(
                    WireCornersTopology, corner_is_not_internal_nor_boundary ) )
            .def( "corner_is_part_of_line_but_not_boundary",
                checked_unique_vertex< WireCornersTopology >(
                    "corner_is_part_of_line_but_not_boundary",
                    &WireCornersTopology::
                        corner_is_part_of_line_but_not_boundary ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( WireCornersTopology,
                    corner_is_part_of_line_but_not_boundary ) )
            .def( "corner_is_incident_to_more_than_two_lines",
                checked_component< WireCornersTopology >(
                    "corner_is_incident_to_more_than_two_lines",
                    &WireCornersTopology::
                        corner_is_incident_to_more_than_two_lines ),
                pybind11::arg( "corner" ),
                DOC( WireCornersTopology,
                    corner_is_incident_to_more_than_two_lines )
                    INSPECTED_COMPONENT_REMARK( "Corner" ) );

        pybind11::class_< WireLinesTopology >( module, "WireLinesTopology",
            pybind11::dynamic_attr(), DOC( WireLinesTopology ) )
            .def( pybind11::init< const Wire& >(), pybind11::arg( "wire" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(),
                DOC( WireLinesTopology,
                    WireLinesTopology ) ". The inspector keeps the Wire alive" )
            .def( "inspect_lines_topology",
                &WireLinesTopology::inspect_lines_topology, ReleaseGil(),
                DOC( WireLinesTopology, inspect_lines_topology ) )
            .def( "wire_lines_topology_is_valid",
                checked_unique_vertex< WireLinesTopology >(
                    "wire_lines_topology_is_valid",
                    &WireLinesTopology::wire_lines_topology_is_valid ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( WireLinesTopology, wire_lines_topology_is_valid ) )
            .def( "line_is_meshed",
                checked_component< WireLinesTopology >(
                    "line_is_meshed", &WireLinesTopology::line_is_meshed ),
                pybind11::arg( "line" ),
                DOC( WireLinesTopology, line_is_meshed )
                    INSPECTED_COMPONENT_REMARK( "Line" ) )
            .def( "line_vertices_are_associated_to_unique_vertices",
                checked_component< WireLinesTopology >(
                    "line_vertices_are_associated_to_unique_vertices",
                    &WireLinesTopology::
                        line_vertices_are_associated_to_unique_vertices ),
                pybind11::arg( "line" ),
                DOC( WireLinesTopology,
                    line_vertices_are_associated_to_unique_vertices )
                    INSPECTED_COMPONENT_REMARK( "Line" ) )
            .def( "vertex_is_part_of_invalid_single_line",
                checked_unique_vertex< WireLinesTopology >(
                    "vertex_is_part_of_invalid_single_line",
                    &WireLinesTopology::vertex_is_part_of_invalid_single_line ),
                pybind11::arg( "unique_vertex_index" ),
                DOC(
                    WireLinesTopology, vertex_is_part_of_invalid_single_line ) )
            .def( "vertex_has_lines_but_is_not_a_corner",
                checked_unique_vertex< WireLinesTopology >(
                    "vertex_has_lines_but_is_not_a_corner",
                    &WireLinesTopology::vertex_has_lines_but_is_not_a_corner ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( WireLinesTopology, vertex_has_lines_but_is_not_a_corner ) )
            .def( "vertex_is_shared_by_more_than_two_line_edges",
                checked_unique_vertex< WireLinesTopology >(
                    "vertex_is_shared_by_more_than_two_line_edges",
                    &WireLinesTopology::
                        vertex_is_shared_by_more_than_two_line_edges ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( WireLinesTopology,
                    vertex_is_shared_by_more_than_two_line_edges ) );

        pybind11::class_< WireTopologyInspector, WireCornersTopology,
            WireLinesTopology >( module, "WireTopologyInspector",
            pybind11::dynamic_attr(), DOC( WireTopologyInspector ) )
            .def( pybind11::init< const Wire& >(), pybind11::arg( "wire" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(),
                DOC( WireTopologyInspector,
                    WireTopologyInspector ) ". The inspector keeps the Wire "
                                            "alive" )
            .def( "wire_topology_is_valid",
                &WireTopologyInspector::wire_topology_is_valid, ReleaseGil(),
                DOC( WireTopologyInspector, wire_topology_is_valid ) )
            .def( "wire_unique_vertices_are_bijectively_linked_to_an_"
                  "existing_component_vertex",
                &WireTopologyInspector::
                    wire_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex,
                ReleaseGil(),
                DOC( WireTopologyInspector,
                    wire_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex ) )
            .def( "wire_is_connected",
                &WireTopologyInspector::wire_is_connected, ReleaseGil(),
                DOC( WireTopologyInspector, wire_is_connected ) )
            .def( "wire_is_open", &WireTopologyInspector::wire_is_open,
                ReleaseGil(), DOC( WireTopologyInspector, wire_is_open ) )
            .def( "inspect_wire_topology",
                &WireTopologyInspector::inspect_wire_topology, ReleaseGil(),
                DOC( WireTopologyInspector, inspect_wire_topology ) );
    }
} // namespace geode
