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
import opengeode_inspector_py_validity as validity


def valid_wire():
    curve = geode.EdgedCurve3D.create()
    builder = geode.EdgedCurveBuilder3D.create(curve)
    for vertex in range(5):
        builder.create_point(geode.Point3D([float(vertex), 0.0, float(vertex)]))
    for vertex in range(4):
        builder.create_edge_with_vertices(vertex, vertex + 1)
    return geode.convert_curve_into_wire(curve, [2])


def disconnected_wire():
    wire = geode.Wire()
    builder = geode.WireBuilder(wire)
    builder.create_unique_vertices(4)
    for chain in range(2):
        line = wire.line(builder.add_line())
        line_builder = builder.line_mesh_builder(line)
        for vertex in range(2):
            line_builder.create_point(geode.Point1D([10.0 * chain + vertex]))
            builder.set_unique_vertex(
                geode.ComponentMeshVertex(line.component_id(), vertex),
                2 * chain + vertex,
            )
            corner = wire.corner(builder.add_corner())
            builder.corner_mesh_builder(corner).create_point(
                geode.Point1D([10.0 * chain + vertex])
            )
            builder.set_unique_vertex(
                geode.ComponentMeshVertex(corner.component_id(), 0),
                2 * chain + vertex,
            )
            builder.add_corner_line_boundary_relationship(corner, line)
        line_builder.create_edge_with_vertices(0, 1)
    return wire


def closed_wire():
    # One closed Line of three edges, ends on the unique vertex of one Corner
    wire = geode.Wire()
    builder = geode.WireBuilder(wire)
    builder.create_unique_vertices(3)
    line = wire.line(builder.add_line())
    line_builder = builder.line_mesh_builder(line)
    for vertex, unique_vertex in enumerate([0, 1, 2, 0]):
        line_builder.create_point(geode.Point1D([float(vertex)]))
        builder.set_unique_vertex(
            geode.ComponentMeshVertex(line.component_id(), vertex), unique_vertex
        )
        if vertex != 0:
            line_builder.create_edge_with_vertices(vertex - 1, vertex)
    corner = wire.corner(builder.add_corner())
    builder.corner_mesh_builder(corner).create_point(geode.Point1D([0.0]))
    builder.set_unique_vertex(geode.ComponentMeshVertex(corner.component_id(), 0), 0)
    builder.add_corner_line_boundary_relationship(corner, line)
    return wire


def check_wire():
    result = validity.is_wire_valid(valid_wire())
    if result.nb_issues() != 0:
        raise ValueError("[Test] A valid Wire should have 0 issues.")
    result = validity.is_wire_valid(disconnected_wire())
    if result.nb_issues() == 0:
        raise ValueError("[Test] A disconnected Wire should be invalid.")
    result = validity.is_wire_valid(closed_wire())
    if result.nb_issues() == 0:
        raise ValueError("[Test] A closed Wire should be invalid.")


if __name__ == "__main__":
    validity.OpenGeodeInspectorValidityLibrary.initialize()
    check_wire()
