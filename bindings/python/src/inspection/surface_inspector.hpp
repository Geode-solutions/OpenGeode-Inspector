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

#include "../docstrings.hpp"
#include <geode/bindings/python/doc.hpp>

#include <string>

#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/inspector/inspection/surface_inspector.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    template < index_t dimension >
    void do_define_surface_inspector( pybind11::module& module )
    {
        using SurfaceMesh = SurfaceMesh< dimension >;
        using SurfaceMeshInspector = SurfaceMeshInspector< dimension >;
        const auto name =
            absl::StrCat( "SurfaceMeshInspector", dimension, "D" );
        pybind11::class_< SurfaceMeshInspector,
            SurfaceMeshAdjacency< dimension >,
            SurfaceMeshColocation< dimension >,
            SurfaceMeshDegeneration< dimension >,
            SurfaceMeshEdgeManifold< dimension >,
            SurfaceMeshVertexManifold< dimension >,
            SurfaceMeshIntersections< dimension >,
            SurfaceMeshNegativeElements< dimension >,
            SurfaceMeshOrientability< dimension >,
            SurfaceMeshIsolation< dimension > >(
            module, name.c_str(), DOC( SurfaceMeshInspector ) )
            .def( pybind11::init< const SurfaceMesh& >(),
                pybind11::arg( "mesh" ), pybind11::keep_alive< 1, 2 >(),
                DOC( SurfaceMeshInspector,
                    SurfaceMeshInspector ) ". The inspector keeps the mesh "
                                           "alive" )
            .def( "inspect_surface", &SurfaceMeshInspector::inspect_surface,
                ReleaseGil(), DOC( SurfaceMeshInspector, inspect_surface ) );

        const auto inspect_function_name =
            absl::StrCat( "inspect_surface", dimension, "D" );
        module.def(
            inspect_function_name.c_str(),
            []( const SurfaceMesh& surface ) {
                const SurfaceMeshInspector inspector{ surface };
                return inspector.inspect_surface();
            },
            pybind11::arg( "surface" ), ReleaseGil(),
            "Inspect the SurfaceMesh with a SurfaceMeshInspector and return "
            "the SurfaceInspectionResult" );
    }

    void define_surface_inspector( pybind11::module& module )
    {
        auto result = define_inspection_result< SurfaceInspectionResult >(
            module, "SurfaceInspectionResult", DOC( SurfaceInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result, SurfaceInspectionResult,
            polygon_edges_with_wrong_adjacency,
            DOC(
                SurfaceInspectionResult, polygon_edges_with_wrong_adjacency ) );
        INSPECTION_RESULT_MEMBER( result, SurfaceInspectionResult,
            colocated_points_groups,
            DOC( SurfaceInspectionResult, colocated_points_groups ) );
        INSPECTION_RESULT_MEMBER( result, SurfaceInspectionResult,
            degenerated_edges,
            DOC( SurfaceInspectionResult, degenerated_edges ) );
        INSPECTION_RESULT_MEMBER( result, SurfaceInspectionResult,
            degenerated_polygons,
            DOC( SurfaceInspectionResult, degenerated_polygons ) );
        INSPECTION_RESULT_MEMBER( result, SurfaceInspectionResult,
            non_manifold_edges,
            DOC( SurfaceInspectionResult, non_manifold_edges ) );
        INSPECTION_RESULT_MEMBER( result, SurfaceInspectionResult,
            non_manifold_vertices,
            DOC( SurfaceInspectionResult, non_manifold_vertices ) );
        INSPECTION_RESULT_MEMBER( result, SurfaceInspectionResult,
            intersecting_elements,
            DOC( SurfaceInspectionResult, intersecting_elements ) );
        INSPECTION_RESULT_MEMBER( result, SurfaceInspectionResult,
            negative_polygons,
            DOC( SurfaceInspectionResult, negative_polygons ) );
        INSPECTION_RESULT_MEMBER( result, SurfaceInspectionResult,
            non_orientable_loops,
            DOC( SurfaceInspectionResult, non_orientable_loops ) );
        INSPECTION_RESULT_MEMBER( result, SurfaceInspectionResult,
            isolated_vertices,
            DOC( SurfaceInspectionResult, isolated_vertices ) );

        do_define_surface_inspector< 2 >( module );
        do_define_surface_inspector< 3 >( module );
    }
} // namespace geode
