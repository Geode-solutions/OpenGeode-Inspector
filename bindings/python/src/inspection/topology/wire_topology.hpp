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
                "Result of the inspection of the topology of the Corners of a "
                "Wire, through the unique vertices" );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult, corners_not_meshed,
            "InspectionIssuesUUID: the uuids of the Corners whose mesh has no "
            "vertex" );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult,
            corners_not_linked_to_a_unique_vertex,
            "InspectionIssuesMapIndex: the vertices of the Corner meshes that "
            "are not linked to a unique vertex, by Corner" );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult,
            unique_vertices_linked_to_multiple_corners,
            "InspectionIssuesIndex: the unique vertices linked to several "
            "Corners" );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult,
            unique_vertices_linked_to_multiple_internals_corner,
            "InspectionIssuesIndex: the unique vertices linked to a Corner "
            "with several embeddings" );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult,
            unique_vertices_linked_to_not_internal_nor_boundary_corner,
            "InspectionIssuesIndex: the unique vertices linked to a Corner "
            "that is neither internal nor boundary" );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult,
            unique_vertices_linked_to_not_boundary_line_corner,
            "InspectionIssuesIndex: the unique vertices linked to the Corner "
            "of a Line without being a boundary of this Line" );
        INSPECTION_RESULT_MEMBER( corners_result,
            WireCornersTopologyInspectionResult,
            corners_incident_to_more_than_two_lines,
            "InspectionIssuesUUID: the uuids of the Corners incident to more "
            "than two Lines (branching of the Wire)" );

        auto lines_result =
            define_inspection_result< WireLinesTopologyInspectionResult >(
                module, "WireLinesTopologyInspectionResult",
                "Result of the inspection of the topology of the Lines of a "
                "Wire, through the unique vertices" );
        INSPECTION_RESULT_MEMBER( lines_result,
            WireLinesTopologyInspectionResult, lines_not_meshed,
            "InspectionIssuesUUID: the uuids of the Lines whose mesh has no "
            "vertex" );
        INSPECTION_RESULT_MEMBER( lines_result,
            WireLinesTopologyInspectionResult,
            lines_not_linked_to_a_unique_vertex,
            "InspectionIssuesMapIndex: the vertices of the Line meshes that "
            "are not linked to a unique vertex, by Line" );
        INSPECTION_RESULT_MEMBER( lines_result,
            WireLinesTopologyInspectionResult,
            unique_vertices_linked_to_a_single_and_invalid_line,
            "InspectionIssuesIndex: the unique vertices linked to a single "
            "Line which is invalid (an end of the Line that is not a "
            "Corner)" );
        INSPECTION_RESULT_MEMBER( lines_result,
            WireLinesTopologyInspectionResult,
            unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner,
            "InspectionIssuesIndex: the unique vertices linked to several "
            "Lines but not to a Corner" );
        INSPECTION_RESULT_MEMBER( lines_result,
            WireLinesTopologyInspectionResult,
            unique_vertices_linked_to_more_than_two_line_edges,
            "InspectionIssuesIndex: the unique vertices shared by more than "
            "two Line edges (branching of the Wire)" );

        auto topology_result =
            define_inspection_result< WireTopologyInspectionResult >( module,
                "WireTopologyInspectionResult",
                "Result of the inspection of the topology of a Wire: one "
                "result per type of component, the issues of the links "
                "between the unique vertices and the component mesh vertices, "
                "and the chains of Lines" );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            corners,
            "WireCornersTopologyInspectionResult: the topology of the "
            "Corners" );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            lines,
            "WireLinesTopologyInspectionResult: the topology of the Lines" );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            unique_vertices_not_linked_to_any_component,
            "InspectionIssuesIndex: the unique vertices not linked to any "
            "component mesh vertex" );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            unique_vertices_linked_to_inexistant_cmv,
            "InspectionIssuesIndex: the unique vertices linked to a component "
            "mesh vertex that does not exist" );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            unique_vertices_nonbijectively_linked_to_cmv,
            "InspectionIssuesIndex: the unique vertices linked to a component "
            "mesh vertex that is linked to another unique vertex" );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            disconnected_chains,
            "InspectionIssuesUUID: the uuids of the Lines that are not in "
            "the first chain of Lines (a Wire is a single connected chain); "
            "each message names the chain of the Line" );
        INSPECTION_RESULT_MEMBER( topology_result, WireTopologyInspectionResult,
            closed_chains,
            "InspectionIssuesUUID: the uuids of the first Line of each closed "
            "chain of Lines (a Wire must be open)" );

        pybind11::class_< WireCornersTopology >( module, "WireCornersTopology",
            pybind11::dynamic_attr(),
            "Inspection of the topology of the Corners of a Wire through the "
            "unique vertices: each unique vertex is linked to at most one "
            "Corner, a Corner is internal to at most one Line, is a boundary "
            "of every Line it is linked to, and is incident to at most two "
            "Lines" )
            .def( pybind11::init< const Wire& >(), pybind11::arg( "wire" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(),
                "Create the inspector of the topology of the Corners of this "
                "Wire. The inspector keeps the Wire alive" )
            .def( "inspect_corners_topology",
                &WireCornersTopology::inspect_corners_topology, ReleaseGil(),
                "Return the WireCornersTopologyInspectionResult: the Corners "
                "that are not meshed, not linked to unique vertices or "
                "incident to more than two Lines, and the unique vertices "
                "with an invalid link to a Corner" )
            .def( "wire_corner_topology_is_valid",
                checked_unique_vertex< WireCornersTopology >(
                    "wire_corner_topology_is_valid",
                    &WireCornersTopology::wire_corner_topology_is_valid ),
                pybind11::arg( "unique_vertex_index" ),
                "Return True if the unique vertex is a valid Corner vertex: it "
                "is linked to at most one Corner, this Corner has at most one "
                "embedding, and is a boundary of every Line it is linked to" )
            .def( "corner_is_meshed",
                checked_component< WireCornersTopology >( "corner_is_meshed",
                    &WireCornersTopology::corner_is_meshed ),
                pybind11::arg( "corner" ),
                "Return True if the mesh of the Corner has vertices. Raise "
                "ValueError if the Corner is not a component of the inspected "
                "model" )
            .def( "corner_vertices_are_associated_to_unique_vertices",
                checked_component< WireCornersTopology >(
                    "corner_vertices_are_associated_to_unique_vertices",
                    &WireCornersTopology::
                        corner_vertices_are_associated_to_unique_vertices ),
                pybind11::arg( "corner" ),
                "Return True if every vertex of the mesh of the Corner is "
                "linked to a unique vertex. Raise ValueError if the Corner is "
                "not a component of the inspected model" )
            .def( "unique_vertex_has_multiple_corners",
                checked_unique_vertex< WireCornersTopology >(
                    "unique_vertex_has_multiple_corners",
                    &WireCornersTopology::unique_vertex_has_multiple_corners ),
                pybind11::arg( "unique_vertex_index" ),
                "Return a message describing the problem if the unique vertex "
                "is part of several active Corners, None otherwise" )
            .def( "corner_has_multiple_embeddings",
                checked_unique_vertex< WireCornersTopology >(
                    "corner_has_multiple_embeddings",
                    &WireCornersTopology::corner_has_multiple_embeddings ),
                pybind11::arg( "unique_vertex_index" ),
                "Return a message describing the problem if the unique vertex "
                "is linked to a Corner with several embeddings, None "
                "otherwise" )
            .def( "corner_is_not_internal_nor_boundary",
                checked_unique_vertex< WireCornersTopology >(
                    "corner_is_not_internal_nor_boundary",
                    &WireCornersTopology::corner_is_not_internal_nor_boundary ),
                pybind11::arg( "unique_vertex_index" ),
                "Return a message describing the problem if the unique vertex "
                "is linked to a Corner that is neither internal (embedded) "
                "nor boundary (incident), None otherwise" )
            .def( "corner_is_part_of_line_but_not_boundary",
                checked_unique_vertex< WireCornersTopology >(
                    "corner_is_part_of_line_but_not_boundary",
                    &WireCornersTopology::
                        corner_is_part_of_line_but_not_boundary ),
                pybind11::arg( "unique_vertex_index" ),
                "Return a message describing the problem if the unique vertex "
                "is linked to a Corner and to a Line this Corner is not a "
                "boundary of, None otherwise" )
            .def( "corner_is_incident_to_more_than_two_lines",
                checked_component< WireCornersTopology >(
                    "corner_is_incident_to_more_than_two_lines",
                    &WireCornersTopology::
                        corner_is_incident_to_more_than_two_lines ),
                pybind11::arg( "corner" ),
                "Return a message describing the problem if the Corner is "
                "incident to more than two active Lines, None otherwise. "
                "Raise ValueError if the Corner is not a component of the "
                "inspected model" );

        pybind11::class_< WireLinesTopology >( module, "WireLinesTopology",
            pybind11::dynamic_attr(),
            "Inspection of the topology of the Lines of a Wire through the "
            "unique vertices: the ends of a Line and the vertices shared by "
            "several Lines are Corners, and a vertex is shared by at most two "
            "Line edges" )
            .def( pybind11::init< const Wire& >(), pybind11::arg( "wire" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(),
                "Create the inspector of the topology of the Lines of this "
                "Wire. The inspector keeps the Wire alive" )
            .def( "inspect_lines_topology",
                &WireLinesTopology::inspect_lines_topology, ReleaseGil(),
                "Return the WireLinesTopologyInspectionResult: the Lines that "
                "are not meshed or not linked to unique vertices, and the "
                "unique vertices with an invalid link to a Line" )
            .def( "wire_lines_topology_is_valid",
                checked_unique_vertex< WireLinesTopology >(
                    "wire_lines_topology_is_valid",
                    &WireLinesTopology::wire_lines_topology_is_valid ),
                pybind11::arg( "unique_vertex_index" ),
                "Return True if the unique vertex is a valid Lines vertex: a "
                "vertex at the end of a single Line or shared by several "
                "Lines is a Corner, and it is shared by at most two Line "
                "edges" )
            .def( "line_is_meshed",
                checked_component< WireLinesTopology >(
                    "line_is_meshed", &WireLinesTopology::line_is_meshed ),
                pybind11::arg( "line" ),
                "Return True if the mesh of the Line has vertices and edges. "
                "Raise ValueError if the Line is not a component of the "
                "inspected model" )
            .def( "line_vertices_are_associated_to_unique_vertices",
                checked_component< WireLinesTopology >(
                    "line_vertices_are_associated_to_unique_vertices",
                    &WireLinesTopology::
                        line_vertices_are_associated_to_unique_vertices ),
                pybind11::arg( "line" ),
                "Return True if every vertex of the mesh of the Line is "
                "linked to a unique vertex. Raise ValueError if the Line is "
                "not a component of the inspected model" )
            .def( "vertex_is_part_of_invalid_single_line",
                checked_unique_vertex< WireLinesTopology >(
                    "vertex_is_part_of_invalid_single_line",
                    &WireLinesTopology::vertex_is_part_of_invalid_single_line ),
                pybind11::arg( "unique_vertex_index" ),
                "Return a message describing the problem if the unique vertex "
                "is part of a single Line and is an end of this Line without "
                "being a Corner, None otherwise" )
            .def( "vertex_has_lines_but_is_not_a_corner",
                checked_unique_vertex< WireLinesTopology >(
                    "vertex_has_lines_but_is_not_a_corner",
                    &WireLinesTopology::vertex_has_lines_but_is_not_a_corner ),
                pybind11::arg( "unique_vertex_index" ),
                "Return a message describing the problem if the unique vertex "
                "is part of several Lines but is not a Corner, None "
                "otherwise" )
            .def( "vertex_is_shared_by_more_than_two_line_edges",
                checked_unique_vertex< WireLinesTopology >(
                    "vertex_is_shared_by_more_than_two_line_edges",
                    &WireLinesTopology::
                        vertex_is_shared_by_more_than_two_line_edges ),
                pybind11::arg( "unique_vertex_index" ),
                "Return a message describing the problem if the unique vertex "
                "is shared by more than two edges of the active Lines (the "
                "Wire branches), None otherwise" );

        pybind11::class_< WireTopologyInspector, WireCornersTopology,
            WireLinesTopology >( module, "WireTopologyInspector",
            pybind11::dynamic_attr(),
            "Inspection of the topology of a Wire through its unique "
            "vertices. It also has the methods of the inspectors of the "
            "Corners and Lines" )
            .def( pybind11::init< const Wire& >(), pybind11::arg( "wire" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(),
                "Create the topology inspector of this Wire. The inspector "
                "keeps the Wire alive" )
            .def( "wire_topology_is_valid",
                &WireTopologyInspector::wire_topology_is_valid, ReleaseGil(),
                "Return True if the Wire is topologically valid through its "
                "unique vertices: it has unique vertices, the meshed "
                "components are linked to unique vertices, the unique "
                "vertices are bijectively linked to existing component mesh "
                "vertices, the unique vertices are valid Corners and Lines "
                "vertices, no active Corner is incident to more than two "
                "active Lines, and the Lines form a single connected chain "
                "which is "
                "open (a closed loop of Lines is not valid)" )
            .def( "wire_unique_vertices_are_bijectively_linked_to_an_"
                  "existing_component_vertex",
                &WireTopologyInspector::
                    wire_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex,
                ReleaseGil(),
                "Return True if every unique vertex is linked to at least one "
                "component mesh vertex, these vertices exist, and each one in "
                "an active component is linked back to the same unique "
                "vertex" )
            .def( "wire_is_connected",
                &WireTopologyInspector::wire_is_connected, ReleaseGil(),
                "Return True if the active Lines of the Wire form at most one "
                "connected chain (Lines are connected through the unique "
                "vertices they share)" )
            .def( "wire_is_open", &WireTopologyInspector::wire_is_open,
                ReleaseGil(),
                "Return True if every chain of active Lines has at least one "
                "end, i.e. a unique vertex shared by exactly one Line edge. A "
                "chain without such a vertex is closed and a Wire must be "
                "open. A Wire without Lines is open" )
            .def( "inspect_wire_topology",
                &WireTopologyInspector::inspect_wire_topology, ReleaseGil(),
                "Return the WireTopologyInspectionResult. When a unique vertex "
                "is linked to a vertex beyond the mesh of its component, a "
                "warning is logged and only the issues of the links between "
                "unique vertices and component mesh vertices are listed (the "
                "inspections of the components are skipped)" );
    }
} // namespace geode
