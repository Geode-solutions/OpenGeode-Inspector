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


def check_colocation1D():
    curve = geode.EdgedCurve1D.create()
    builder = geode.EdgedCurveBuilder1D.create(curve)
    builder.create_vertices(4)
    for vertex, value in enumerate([0.0, 1.0, 1.0, 3.0]):
        builder.set_point(vertex, geode.Point1D([value]))

    colocation_inspector = inspector.EdgedCurveColocation1D(curve)
    if not colocation_inspector.mesh_has_colocated_points():
        raise ValueError(
            "[Test] 1D EdgedCurve doesn't have colocated points whereas it should."
        )
    issues = colocation_inspector.colocated_points_groups()
    if not issues.nb_issues() == 1:
        raise ValueError(
            "[Test] 1D EdgedCurve has wrong number of colocated points groups."
        )
    if not sorted(issues.issues()[0]) == [1, 2]:
        raise ValueError("[Test] 1D EdgedCurve has wrong colocated points group.")

    builder.set_point(2, geode.Point1D([2.0]))
    colocation_inspector = inspector.EdgedCurveColocation1D(curve)
    if colocation_inspector.mesh_has_colocated_points():
        raise ValueError(
            "[Test] 1D EdgedCurve has colocated points when it should have none."
        )


def check_non_colocation2D():
    curve = geode.EdgedCurve2D.create()
    builder = geode.EdgedCurveBuilder2D.create(curve)
    builder.create_vertices(4)
    builder.set_point(0, geode.Point2D([0.0, 2.0]))
    builder.set_point(1, geode.Point2D([2.0, 0.0]))
    builder.set_point(2, geode.Point2D([1.0, 4.0]))
    builder.set_point(3, geode.Point2D([3.0, 3.0]))

    colocation_inspector = inspector.EdgedCurveColocation2D(curve)
    if colocation_inspector.mesh_has_colocated_points():
        raise ValueError(
            "[Test] EdgedCurve has colocated points when it should have none."
        )
    if not colocation_inspector.colocated_points_groups().nb_issues() == 0:
        raise ValueError("[Test] EdgedCurve has more colocated points than it should.")


def check_colocation2D():
    curve = geode.EdgedCurve2D.create()
    builder = geode.EdgedCurveBuilder2D.create(curve)
    builder.create_vertices(7)
    builder.set_point(0, geode.Point2D([0.0, 2.0]))
    builder.set_point(1, geode.Point2D([0.0, 2.0]))
    builder.set_point(2, geode.Point2D([0.0, 0.0]))
    builder.set_point(3, geode.Point2D([2.0, 0.0]))
    builder.set_point(4, geode.Point2D([1.0, 4.0]))
    builder.set_point(5, geode.Point2D([2.0, geode.GLOBAL_EPSILON / 2]))
    builder.set_point(6, geode.Point2D([geode.GLOBAL_EPSILON / 1.1, 2.0]))

    colocation_inspector = inspector.EdgedCurveColocation2D(curve)
    if not colocation_inspector.mesh_has_colocated_points():
        raise ValueError(
            "[Test] EdgedCurve doesn't have colocated points whereas it should have several."
        )
    issues = colocation_inspector.colocated_points_groups()
    if not issues.nb_issues() == 2:
        raise ValueError(
            "[Test] EdgedCurve has wrong number of colocated points groups."
        )
    first_colocated_points_group = [0, 1, 6]
    second_colocated_points_group = [3, 5]
    if (
        not issues.issues()[0] == first_colocated_points_group
        and not issues.issues()[0] == second_colocated_points_group
    ):
        raise ValueError("[Test] EdgedCurve has wrong first colocated points group.")
    if (
        not issues.issues()[1] == first_colocated_points_group
        and not issues.issues()[1] == second_colocated_points_group
    ):
        raise ValueError("[Test] EdgedCurve has wrong second colocated points group.")


def check_non_colocation3D():
    curve = geode.EdgedCurve3D.create()
    builder = geode.EdgedCurveBuilder3D.create(curve)
    builder.create_vertices(4)
    builder.set_point(0, geode.Point3D([0.0, 2.0, 0.0]))
    builder.set_point(1, geode.Point3D([2.0, 0.0, 0.5]))
    builder.set_point(2, geode.Point3D([1.0, 4.0, 1.0]))
    builder.set_point(3, geode.Point3D([3.0, 3.0, 2.0]))

    colocation_inspector = inspector.EdgedCurveColocation3D(curve)
    if colocation_inspector.mesh_has_colocated_points():
        raise ValueError(
            "[Test] (3D) EdgedCurve has colocated points when it should have none."
        )
    if not colocation_inspector.colocated_points_groups().nb_issues() == 0:
        raise ValueError(
            "[Test] (3D) EdgedCurve has more colocated points than it should."
        )


def check_colocation3D():
    curve = geode.EdgedCurve3D.create()
    builder = geode.EdgedCurveBuilder3D.create(curve)
    builder.create_vertices(7)
    builder.set_point(0, geode.Point3D([0.0, 2.0, 1.0]))
    builder.set_point(1, geode.Point3D([0.0, 2.0, 1.0]))
    builder.set_point(2, geode.Point3D([0.0, 0.0, 0.0]))
    builder.set_point(3, geode.Point3D([2.0, 0.0, 0.0]))
    builder.set_point(4, geode.Point3D([1.0, 4.0, 3.0]))
    builder.set_point(
        5, geode.Point3D([2.0, geode.GLOBAL_EPSILON / 2, geode.GLOBAL_EPSILON / 2])
    )
    builder.set_point(6, geode.Point3D([geode.GLOBAL_EPSILON / 1.1, 2.0, 1.0]))

    colocation_inspector = inspector.EdgedCurveColocation3D(curve)
    if not colocation_inspector.mesh_has_colocated_points():
        raise ValueError(
            "[Test] (3D) EdgedCurve doesn't have colocated points whereas it should have several."
        )
    issues = colocation_inspector.colocated_points_groups()
    if not issues.nb_issues() == 2:
        raise ValueError(
            "[Test] (3D) EdgedCurve has wrong number ofgroup of colocated points."
        )
    first_colocated_points_group = [0, 1, 6]
    second_colocated_points_group = [3, 5]
    if (
        not issues.issues()[0] == first_colocated_points_group
        and not issues.issues()[0] == second_colocated_points_group
    ):
        raise ValueError(
            "[Test] (3D) EdgedCurve has wrong first colocated points group."
        )
    if (
        not issues.issues()[1] == first_colocated_points_group
        and not issues.issues()[1] == second_colocated_points_group
    ):
        raise ValueError(
            "[Test] (3D) EdgedCurve has wrong second colocated points group."
        )


if __name__ == "__main__":
    inspector.OpenGeodeInspectorInspectionLibrary.initialize()
    check_colocation1D()
    check_non_colocation2D()
    check_colocation2D()
    check_non_colocation3D()
    check_colocation3D()
