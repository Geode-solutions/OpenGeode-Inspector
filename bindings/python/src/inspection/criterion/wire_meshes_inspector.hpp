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
#include <geode/bindings/python/doc.hpp>

#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/inspection/criterion/wire_meshes_inspector.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_wire_meshes_inspector( pybind11::module& module )
    {
        auto result = define_inspection_result< WireMeshesInspectionResult >(
            module, "WireMeshesInspectionResult",
            DOC( WireMeshesInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result, WireMeshesInspectionResult,
            unique_vertices_colocation,
            DOC( WireMeshesInspectionResult, unique_vertices_colocation ) );
        INSPECTION_RESULT_MEMBER( result, WireMeshesInspectionResult,
            meshes_colocation,
            DOC( WireMeshesInspectionResult, meshes_colocation ) );
        INSPECTION_RESULT_MEMBER( result, WireMeshesInspectionResult,
            meshes_degenerations,
            DOC( WireMeshesInspectionResult, meshes_degenerations ) );
        INSPECTION_RESULT_MEMBER( result, WireMeshesInspectionResult,
            meshes_branching,
            DOC( WireMeshesInspectionResult, meshes_branching ) );

        pybind11::class_< WireMeshesInspector, WireUniqueVerticesColocation,
            WireComponentMeshesColocation, WireComponentMeshesDegeneration,
            WireComponentMeshesBranching >(
            module, "WireMeshesInspector", DOC( WireMeshesInspector ) )
            .def( pybind11::init< const Wire& >(), pybind11::arg( "wire" ),
                pybind11::keep_alive< 1, 2 >(), ReleaseGil(),
                DOC( WireMeshesInspector,
                    WireMeshesInspector ) ". The inspector keeps the Wire "
                                          "alive" )
            .def( "inspect_wire_meshes",
                &WireMeshesInspector::inspect_wire_meshes, ReleaseGil(),
                DOC( WireMeshesInspector, inspect_wire_meshes ) );
    }
} // namespace geode
