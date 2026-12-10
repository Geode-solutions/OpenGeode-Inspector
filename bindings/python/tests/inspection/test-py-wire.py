# -*- coding: utf-8 -*-
# Copyright (c) 2019 - 2026 Geode-solutions
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.


import geode_test_env

import opengeode as geode
import opengeode_inspector_py_inspection as inspector


def check(condition, message):
    if not condition:
        raise ValueError("[Test] " + message)


def valid_wire():
    # Chain of 5 vertices, with a Corner at each end and one in the middle
    curve = geode.EdgedCurve3D.create()
    builder = geode.EdgedCurveBuilder3D.create(curve)
    for vertex in range(5):
        builder.create_point(geode.Point3D([float(vertex), 0.0, float(vertex)]))
    for vertex in range(4):
        builder.create_edge_with_vertices(vertex, vertex + 1)
    return geode.convert_curve_into_wire(curve, [2])


def add_corner(wire, builder, unique_vertex, abscissa):
    corner = wire.corner(builder.add_corner())
    builder.corner_mesh_builder(corner).create_point(geode.Point1D([abscissa]))
    builder.set_unique_vertex(
        geode.ComponentMeshVertex(corner.component_id(), 0), unique_vertex
    )
    return corner


def add_line(wire, builder, unique_vertices, abscissas):
    line = wire.line(builder.add_line())
    line_builder = builder.line_mesh_builder(line)
    for vertex, unique_vertex in enumerate(unique_vertices):
        line_builder.create_point(geode.Point1D([abscissas[vertex]]))
        builder.set_unique_vertex(
            geode.ComponentMeshVertex(line.component_id(), vertex), unique_vertex
        )
        if vertex != 0:
            line_builder.create_edge_with_vertices(vertex - 1, vertex)
    return line


def add_chain(wire, builder, unique_vertices, abscissas):
    line = add_line(wire, builder, unique_vertices, abscissas)
    builder.add_corner_line_boundary_relationship(
        add_corner(wire, builder, unique_vertices[0], abscissas[0]), line
    )
    builder.add_corner_line_boundary_relationship(
        add_corner(wire, builder, unique_vertices[-1], abscissas[-1]), line
    )


def branching_wire():
    wire = geode.Wire()
    builder = geode.WireBuilder(wire)
    builder.create_unique_vertices(4)
    center = add_corner(wire, builder, 0, 0.0)
    for branch in range(1, 4):
        line = add_line(wire, builder, [0, branch], [0.0, float(branch)])
        builder.add_corner_line_boundary_relationship(center, line)
        builder.add_corner_line_boundary_relationship(
            add_corner(wire, builder, branch, float(branch)), line
        )
    return wire


def disconnected_wire():
    wire = geode.Wire()
    builder = geode.WireBuilder(wire)
    builder.create_unique_vertices(4)
    add_chain(wire, builder, [0, 1], [0.0, 1.0])
    add_chain(wire, builder, [2, 3], [10.0, 11.0])
    return wire


def closed_wire():
    # Two Lines A to B and B to A
    wire = geode.Wire()
    builder = geode.WireBuilder(wire)
    builder.create_unique_vertices(2)
    corner_a = add_corner(wire, builder, 0, 0.0)
    corner_b = add_corner(wire, builder, 1, 1.0)
    forward = add_line(wire, builder, [0, 1], [0.0, 1.0])
    builder.add_corner_line_boundary_relationship(corner_a, forward)
    builder.add_corner_line_boundary_relationship(corner_b, forward)
    backward = add_line(wire, builder, [1, 0], [1.0, 0.0])
    builder.add_corner_line_boundary_relationship(corner_b, backward)
    builder.add_corner_line_boundary_relationship(corner_a, backward)
    return wire


def degenerated_edge_wire():
    wire = geode.Wire()
    builder = geode.WireBuilder(wire)
    builder.create_unique_vertices(3)
    add_chain(wire, builder, [0, 1, 2], [0.0, 0.0, 1.0])
    return wire


def check_valid_wire():
    wire = valid_wire()
    inspection = inspector.WireInspector(wire)
    result = inspection.inspect_wire()
    check(result.nb_issues() == 0, "A valid Wire has no issue: " + result.string())
    check(inspection.wire_topology_is_valid(), "The topology is valid")
    check(inspection.wire_is_connected(), "The valid Wire is connected")
    check(
        inspector.inspect_wire(wire).nb_issues() == 0,
        "inspect_wire gives the same result",
    )


def check_branching_wire():
    wire = branching_wire()
    result = inspector.WireInspector(wire).inspect_wire()
    topology = result.topology
    check(
        topology.corners.corners_incident_to_more_than_two_lines.nb_issues() == 1,
        "one Corner is incident to three Lines",
    )
    check(
        topology.lines.unique_vertices_linked_to_more_than_two_line_edges.nb_issues()
        == 1,
        "one unique vertex is shared by three edges",
    )
    check(topology.disconnected_chains.nb_issues() == 0, "the Wire is connected")
    corner_inspector = inspector.WireCornersTopology(wire)
    center = [
        corner
        for corner in wire.corners()
        if wire.nb_incidences(corner.id()) == 3
    ]
    check(len(center) == 1, "one Corner has three Lines")
    check(
        "incident to 3 Lines"
        in corner_inspector.corner_is_incident_to_more_than_two_lines(center[0]),
        "message of the Corner",
    )
    check(
        inspector.WireLinesTopology(
            wire
        ).vertex_is_shared_by_more_than_two_line_edges(0)
        is not None,
        "message of the unique vertex",
    )


def check_disconnected_wire():
    wire = disconnected_wire()
    topology_inspector = inspector.WireTopologyInspector(wire)
    result = topology_inspector.inspect_wire_topology()
    check(result.disconnected_chains.nb_issues() == 1, "two chains")
    line_ids = [line.id() for line in wire.lines()]
    check(
        result.disconnected_chains.issues()[0] in line_ids,
        "the disconnected Line is reported by its uuid",
    )
    check(
        "is in chain 1 of the 2 chains" in result.disconnected_chains.string(),
        "the message names the chain of the Line",
    )
    check(result.nb_issues() == 1, "only the chains are reported")
    check(not topology_inspector.wire_is_connected(), "not connected")
    check(not topology_inspector.wire_topology_is_valid(), "not valid")


def check_closed_wire():
    wire = closed_wire()
    topology_inspector = inspector.WireTopologyInspector(wire)
    result = topology_inspector.inspect_wire_topology()
    check(result.closed_chains.nb_issues() == 1, "one closed chain")
    check(
        "a Wire must be open" in result.closed_chains.string(),
        "the message says a Wire must be open",
    )
    check(not topology_inspector.wire_is_open(), "a closed Wire is not open")
    check(not topology_inspector.wire_topology_is_valid(), "not valid")
    check(
        inspector.WireTopologyInspector(valid_wire()).wire_is_open(),
        "the valid Wire is open",
    )


def check_meshes():
    result = inspector.WireMeshesInspector(degenerated_edge_wire()).inspect_wire_meshes()
    check(
        result.meshes_degenerations.degenerated_edges.nb_issues() == 1,
        "one degenerated edge",
    )
    check(result.meshes_branching.nb_issues() == 0, "no branching in the meshes")
    check(
        inspector.WireComponentMeshesDegeneration(valid_wire())
        .inspect_elements_degeneration()
        .nb_issues()
        == 0,
        "no degenerated edge in a valid Wire",
    )
    check(
        inspector.WireComponentMeshesBranching(valid_wire())
        .inspect_branching_vertices()
        .nb_issues()
        == 0,
        "no branching vertex in a valid Wire",
    )
    check(
        inspector.WireUniqueVerticesColocation(valid_wire())
        .inspect_unique_vertices()
        .nb_issues()
        == 0,
        "no colocated unique vertex in a valid Wire",
    )
    check(
        inspector.WireComponentMeshesColocation(valid_wire())
        .inspect_meshes_point_colocations()
        .nb_issues()
        == 0,
        "no colocated vertex in a valid Wire",
    )


def check_branching_line_mesh():
    wire = geode.Wire()
    builder = geode.WireBuilder(wire)
    builder.create_unique_vertices(2)
    add_chain(wire, builder, [0, 1], [0.0, 1.0])
    line = list(wire.lines())[0]
    line_builder = builder.line_mesh_builder(line)
    for abscissa in [2.0, 3.0]:
        line_builder.create_point(geode.Point1D([abscissa]))
        line_builder.create_edge_with_vertices(
            0, line.mesh().nb_vertices() - 1
        )
    result = inspector.WireComponentMeshesBranching(wire).inspect_branching_vertices()
    check(result.branching_vertices.nb_issues() == 1, "one branching vertex")


def check_component_arguments():
    wire = valid_wire()
    corner_inspector = inspector.WireCornersTopology(wire)
    other_wire = valid_wire()
    other_corner = list(other_wire.corners())[0]
    try:
        corner_inspector.corner_is_incident_to_more_than_two_lines(other_corner)
    except ValueError:
        return
    raise ValueError("[Test] A Corner of another Wire should be refused")


if __name__ == "__main__":
    inspector.OpenGeodeInspectorInspectionLibrary.initialize()
    check_valid_wire()
    check_branching_wire()
    check_disconnected_wire()
    check_closed_wire()
    check_meshes()
    check_branching_line_mesh()
    check_component_arguments()
