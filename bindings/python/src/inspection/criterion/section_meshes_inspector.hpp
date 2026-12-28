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

#include <geode/model/representation/core/section.hpp>

#include <geode/inspector/inspection/criterion/section_meshes_inspector.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_section_meshes_inspector( pybind11::module& module )
    {
        auto result = define_inspection_result< SectionMeshesInspectionResult >(
            module, "SectionMeshesInspectionResult",
            DOC( SectionMeshesInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result, SectionMeshesInspectionResult,
            unique_vertices_colocation,
            DOC( SectionMeshesInspectionResult, unique_vertices_colocation ) );
        INSPECTION_RESULT_MEMBER( result, SectionMeshesInspectionResult,
            meshes_colocation,
            DOC( SectionMeshesInspectionResult, meshes_colocation ) );
        INSPECTION_RESULT_MEMBER( result, SectionMeshesInspectionResult,
            meshes_adjacencies,
            DOC( SectionMeshesInspectionResult, meshes_adjacencies ) );
        INSPECTION_RESULT_MEMBER( result, SectionMeshesInspectionResult,
            meshes_degenerations,
            DOC( SectionMeshesInspectionResult, meshes_degenerations ) );
        INSPECTION_RESULT_MEMBER( result, SectionMeshesInspectionResult,
            meshes_intersections,
            DOC( SectionMeshesInspectionResult, meshes_intersections ) );
        INSPECTION_RESULT_MEMBER( result, SectionMeshesInspectionResult,
            meshes_non_manifolds,
            DOC( SectionMeshesInspectionResult, meshes_non_manifolds ) );
        INSPECTION_RESULT_MEMBER( result, SectionMeshesInspectionResult,
            meshes_negative_elements,
            DOC( SectionMeshesInspectionResult, meshes_negative_elements ) );
        INSPECTION_RESULT_MEMBER( result, SectionMeshesInspectionResult,
            meshes_orientability,
            DOC( SectionMeshesInspectionResult, meshes_orientability ) );

        pybind11::class_< SectionMeshesInspector,
            SectionUniqueVerticesColocation, SectionComponentMeshesAdjacency,
            SectionComponentMeshesColocation,
            SectionComponentMeshesDegeneration, SectionComponentMeshesManifold,
            SectionComponentMeshesNegativeElements,
            SectionComponentMeshesOrientability, SectionMeshesIntersections >(
            module, "SectionMeshesInspector", DOC( SectionMeshesInspector ) )
            .def( pybind11::init< const Section& >(),
                pybind11::arg( "section" ), pybind11::keep_alive< 1, 2 >(),
                ReleaseGil(),
                DOC( SectionMeshesInspector,
                    SectionMeshesInspector ) ". The inspector keeps the "
                                             "Section alive" )
            .def( "inspect_section_meshes",
                &SectionMeshesInspector::inspect_section_meshes, ReleaseGil(),
                DOC( SectionMeshesInspector, inspect_section_meshes ) );
    }
} // namespace geode
