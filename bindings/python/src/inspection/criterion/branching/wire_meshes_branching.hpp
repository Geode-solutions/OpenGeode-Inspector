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

#include <geode/inspector/inspection/criterion/branching/wire_meshes_branching.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_wire_meshes_branching( pybind11::module& module )
    {
        auto result =
            define_inspection_result< WireMeshesBranchingInspectionResult >(
                module, "WireMeshesBranchingInspectionResult",
                "Result of the inspection of the branching vertices in the "
                "meshes of the Lines of a Wire" );
        INSPECTION_RESULT_MEMBER( result, WireMeshesBranchingInspectionResult,
            branching_vertices,
            "InspectionIssuesMapIndex: the indices of the vertices with more "
            "than two edges around them, by Line (vertex indices of the "
            "mesh)" );

        pybind11::class_< WireComponentMeshesBranching >( module,
            "WireComponentMeshesBranching",
            "Inspection of the branching vertices (in more than two edges) in "
            "the meshes of the active Lines of a Wire" )
            .def( pybind11::init< const Wire& >(), pybind11::arg( "wire" ),
                pybind11::keep_alive< 1, 2 >(),
                "Create the inspector of the branching vertices of the "
                "meshes of this Wire. The inspector keeps the Wire alive" )
            .def( "inspect_branching_vertices",
                &WireComponentMeshesBranching::inspect_branching_vertices,
                ReleaseGil(),
                "Return the WireMeshesBranchingInspectionResult: the vertices "
                "of the Line meshes that are in more than two edges" );
    }
} // namespace geode
