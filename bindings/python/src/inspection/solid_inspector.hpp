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

#include <geode/mesh/core/solid_mesh.hpp>

#include <geode/inspector/inspection/solid_inspector.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    template < index_t dimension >
    void do_define_solid_inspector( pybind11::module& module )
    {
        using SolidMesh = SolidMesh< dimension >;
        using SolidMeshInspector = SolidMeshInspector< dimension >;
        const auto name = absl::StrCat( "SolidMeshInspector", dimension, "D" );
        pybind11::class_< SolidMeshInspector, SolidMeshAdjacency< dimension >,
            SolidMeshColocation< dimension >,
            SolidMeshDegeneration< dimension >,
            SolidMeshVertexManifold< dimension >,
            SolidMeshEdgeManifold< dimension >,
            SolidMeshFacetManifold< dimension >,
            SolidMeshNegativeElements< dimension >,
            SolidMeshIsolation< dimension > >(
            module, name.c_str(), DOC( SolidMeshInspector ) )
            .def( pybind11::init< const SolidMesh& >(), pybind11::arg( "mesh" ),
                pybind11::keep_alive< 1, 2 >(),
                DOC( SolidMeshInspector,
                    SolidMeshInspector ) ". The inspector keeps the mesh "
                                         "alive" )
            .def( "inspect_solid", &SolidMeshInspector::inspect_solid,
                ReleaseGil(), DOC( SolidMeshInspector, inspect_solid ) );

        const auto inspect_function_name =
            absl::StrCat( "inspect_solid", dimension, "D" );
        module.def(
            inspect_function_name.c_str(),
            []( const SolidMesh& solid ) {
                const SolidMeshInspector inspector{ solid };
                return inspector.inspect_solid();
            },
            pybind11::arg( "solid" ), ReleaseGil(),
            "Inspect the SolidMesh with a SolidMeshInspector and return the "
            "SolidInspectionResult" );
    }

    void define_solid_inspector( pybind11::module& module )
    {
        auto result = define_inspection_result< SolidInspectionResult >(
            module, "SolidInspectionResult", DOC( SolidInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result, SolidInspectionResult,
            polyhedron_facets_with_wrong_adjacency,
            DOC( SolidInspectionResult,
                polyhedron_facets_with_wrong_adjacency ) );
        INSPECTION_RESULT_MEMBER( result, SolidInspectionResult,
            colocated_points_groups,
            DOC( SolidInspectionResult, colocated_points_groups ) );
        INSPECTION_RESULT_MEMBER( result, SolidInspectionResult,
            degenerated_edges,
            DOC( SolidInspectionResult, degenerated_edges ) );
        INSPECTION_RESULT_MEMBER( result, SolidInspectionResult,
            degenerated_polyhedra,
            DOC( SolidInspectionResult, degenerated_polyhedra ) );
        INSPECTION_RESULT_MEMBER( result, SolidInspectionResult,
            non_manifold_vertices,
            DOC( SolidInspectionResult, non_manifold_vertices ) );
        INSPECTION_RESULT_MEMBER( result, SolidInspectionResult,
            non_manifold_edges,
            DOC( SolidInspectionResult, non_manifold_edges ) );
        INSPECTION_RESULT_MEMBER( result, SolidInspectionResult,
            non_manifold_facets,
            DOC( SolidInspectionResult, non_manifold_facets ) );
        INSPECTION_RESULT_MEMBER( result, SolidInspectionResult,
            negative_polyhedra,
            DOC( SolidInspectionResult, negative_polyhedra ) );
        INSPECTION_RESULT_MEMBER( result, SolidInspectionResult,
            isolated_vertices,
            DOC( SolidInspectionResult, isolated_vertices ) );

        do_define_solid_inspector< 3 >( module );
    }
} // namespace geode
