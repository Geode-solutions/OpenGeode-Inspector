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


def point(dimension, x, y):
    if dimension == 1:
        return geode.Point1D([x])
    if dimension == 2:
        return geode.Point2D([x, y])
    return geode.Point3D([x, y, 0.0])


def create_curve(dimension):
    curve = getattr(geode, "EdgedCurve" + str(dimension) + "D").create()
    builder = getattr(geode, "EdgedCurveBuilder" + str(dimension) + "D").create(curve)
    builder.create_vertices(5)
    for vertex in range(5):
        builder.set_point(vertex, point(dimension, float(vertex), float(vertex % 2)))
    builder.create_edge_with_vertices(0, 1)
    builder.create_edge_with_vertices(1, 2)
    builder.create_edge_with_vertices(2, 3)
    return curve, builder


def check_no_branching(dimension):
    curve, builder = create_curve(dimension)

    branching_inspector = getattr(
        inspector, "EdgedCurveBranching" + str(dimension) + "D"
    )(curve)
    if branching_inspector.mesh_has_branching_vertices():
        raise ValueError(
            "[Test] EdgedCurve is shown with branching vertices whereas it has none."
        )
    if not branching_inspector.branching_vertices().nb_issues() == 0:
        raise ValueError("[Test] EdgedCurve has more branching vertices than it should.")


def check_branching(dimension):
    curve, builder = create_curve(dimension)
    builder.create_edge_with_vertices(1, 4)

    branching_inspector = getattr(
        inspector, "EdgedCurveBranching" + str(dimension) + "D"
    )(curve)
    if not branching_inspector.mesh_has_branching_vertices():
        raise ValueError(
            "[Test] EdgedCurve is shown without branching vertices whereas it has one."
        )
    branching_vertices = branching_inspector.branching_vertices()
    if not branching_vertices.nb_issues() == 1:
        raise ValueError("[Test] EdgedCurve has wrong number of branching vertices.")
    if not branching_vertices.issues()[0] == 1:
        raise ValueError("[Test] EdgedCurve has wrong branching vertices.")

    result = getattr(inspector, "inspect_edged_curve" + str(dimension) + "D")(curve)
    if not result.branching_vertices.nb_issues() == 1:
        raise ValueError(
            "[Test] EdgedCurve inspection has wrong number of branching vertices."
        )


if __name__ == "__main__":
    inspector.OpenGeodeInspectorInspectionLibrary.initialize()
    for dimension in [1, 2, 3]:
        check_no_branching(dimension)
        check_branching(dimension)
