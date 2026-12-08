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

#include <geode/inspector/inspection/criterion/wire_meshes_inspector.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_wire_meshes_inspector( pybind11::module& module )
    {
        auto result = define_inspection_result< WireMeshesInspectionResult >(
            module, "WireMeshesInspectionResult",
            "Result of the inspection of the meshes of a Wire: one result per "
            "criterion" );
        INSPECTION_RESULT_MEMBER( result, WireMeshesInspectionResult,
            unique_vertices_colocation,
            "UniqueVerticesInspectionResult: the colocation of the unique "
            "vertices" );
        INSPECTION_RESULT_MEMBER( result, WireMeshesInspectionResult,
            meshes_colocation,
            "MeshesColocationInspectionResult: the colocated vertices of the "
            "component meshes" );
        INSPECTION_RESULT_MEMBER( result, WireMeshesInspectionResult,
            meshes_degenerations,
            "WireMeshesDegenerationInspectionResult: the degenerated "
            "edges of the component meshes" );
        INSPECTION_RESULT_MEMBER( result, WireMeshesInspectionResult,
            meshes_branching,
            "WireMeshesBranchingInspectionResult: the branching vertices of "
            "the Line meshes" );

        pybind11::class_< WireMeshesInspector, WireUniqueVerticesColocation,
            WireComponentMeshesColocation, WireComponentMeshesDegeneration,
            WireComponentMeshesBranching >( module, "WireMeshesInspector",
            "Inspection of the meshes of a Wire: the unique vertices "
            "colocation, and the colocation, degeneration and branching of "
            "the component meshes. It also has the methods of each of these "
            "inspectors" )
            .def( pybind11::init< const Wire& >(), pybind11::arg( "wire" ),
                pybind11::keep_alive< 1, 2 >(), ReleaseGil(),
                "Create the inspector of the meshes of this Wire. The "
                "inspector keeps the Wire alive" )
            .def( "inspect_wire_meshes",
                &WireMeshesInspector::inspect_wire_meshes, ReleaseGil(),
                "Return the WireMeshesInspectionResult: the result of every "
                "inspection of the meshes of the Wire" );
    }
} // namespace geode
