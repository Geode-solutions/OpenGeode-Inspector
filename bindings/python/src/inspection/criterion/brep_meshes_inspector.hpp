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

#include <geode/model/representation/core/brep.hpp>

#include <geode/inspector/inspection/criterion/brep_meshes_inspector.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_brep_meshes_inspector( pybind11::module& module )
    {
        auto result = define_inspection_result< BRepMeshesInspectionResult >(
            module, "BRepMeshesInspectionResult",
            DOC( BRepMeshesInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesInspectionResult,
            unique_vertices_colocation,
            DOC( BRepMeshesInspectionResult, unique_vertices_colocation ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesInspectionResult,
            meshes_colocation,
            DOC( BRepMeshesInspectionResult, meshes_colocation ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesInspectionResult,
            meshes_adjacencies,
            DOC( BRepMeshesInspectionResult, meshes_adjacencies ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesInspectionResult,
            meshes_degenerations,
            DOC( BRepMeshesInspectionResult, meshes_degenerations ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesInspectionResult,
            meshes_intersections,
            DOC( BRepMeshesInspectionResult, meshes_intersections ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesInspectionResult,
            meshes_non_manifolds,
            DOC( BRepMeshesInspectionResult, meshes_non_manifolds ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesInspectionResult,
            meshes_negative_elements,
            DOC( BRepMeshesInspectionResult, meshes_negative_elements ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesInspectionResult,
            meshes_orientability,
            DOC( BRepMeshesInspectionResult, meshes_orientability ) );

        pybind11::class_< BRepMeshesInspector, BRepUniqueVerticesColocation,
            BRepComponentMeshesAdjacency, BRepComponentMeshesColocation,
            BRepComponentMeshesDegeneration, BRepComponentMeshesManifold,
            BRepComponentMeshesNegativeElements,
            BRepComponentMeshesOrientability, BRepMeshesIntersections >(
            module, "BRepMeshesInspector", DOC( BRepMeshesInspector ) )
            .def( pybind11::init< const BRep& >(), pybind11::arg( "brep" ),
                pybind11::keep_alive< 1, 2 >(), ReleaseGil(),
                DOC( BRepMeshesInspector,
                    BRepMeshesInspector ) ". The inspector keeps the BRep "
                                          "alive" )
            .def( "inspect_brep_meshes",
                &BRepMeshesInspector::inspect_brep_meshes, ReleaseGil(),
                DOC( BRepMeshesInspector, inspect_brep_meshes ) );
    }
} // namespace geode
