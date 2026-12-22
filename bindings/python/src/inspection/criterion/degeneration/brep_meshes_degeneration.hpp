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
#include "../../../docstrings.hpp"
#include <geode/bindings/python/doc.hpp>

#include <geode/model/representation/core/brep.hpp>

#include <geode/inspector/inspection/criterion/degeneration/brep_meshes_degeneration.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_brep_meshes_degeneration( pybind11::module& module )
    {
        auto result =
            define_inspection_result< BRepMeshesDegenerationInspectionResult >(
                module, "BRepMeshesDegenerationInspectionResult",
                DOC( BRepMeshesDegenerationInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result,
            BRepMeshesDegenerationInspectionResult, degenerated_edges,
            DOC( BRepMeshesDegenerationInspectionResult, degenerated_edges ) );
        INSPECTION_RESULT_MEMBER( result,
            BRepMeshesDegenerationInspectionResult, degenerated_polygons,
            DOC( BRepMeshesDegenerationInspectionResult,
                degenerated_polygons ) );
        INSPECTION_RESULT_MEMBER( result,
            BRepMeshesDegenerationInspectionResult, degenerated_polyhedra,
            DOC( BRepMeshesDegenerationInspectionResult,
                degenerated_polyhedra ) );

        pybind11::class_< BRepComponentMeshesDegeneration >( module,
            "BRepComponentMeshesDegeneration",
            DOC( BRepComponentMeshesDegeneration ) )
            .def( pybind11::init< const BRep& >(), pybind11::arg( "brep" ),
                pybind11::keep_alive< 1, 2 >(),
                DOC( BRepComponentMeshesDegeneration,
                    BRepComponentMeshesDegeneration ) ". The inspector keeps "
                                                      "the BRep alive" )
            .def( "inspect_elements_degeneration",
                &BRepComponentMeshesDegeneration::inspect_elements_degeneration,
                ReleaseGil(),
                DOC( BRepComponentMeshesDegeneration,
                    inspect_elements_degeneration ) )
            .def( "inspect_edges_degeneration",
                &BRepComponentMeshesDegeneration::inspect_edges_degeneration,
                pybind11::arg( "threshold" ), ReleaseGil(),
                DOC( BRepComponentMeshesDegeneration,
                    inspect_edges_degeneration ) )
            .def( "inspect_polygons_degeneration",
                &BRepComponentMeshesDegeneration::inspect_polygons_degeneration,
                pybind11::arg( "threshold" ), ReleaseGil(),
                DOC( BRepComponentMeshesDegeneration,
                    inspect_polygons_degeneration ) )
            .def( "inspect_polyhedra_degeneration",
                &BRepComponentMeshesDegeneration::
                    inspect_polyhedra_degeneration,
                pybind11::arg( "threshold" ), ReleaseGil(),
                DOC( BRepComponentMeshesDegeneration,
                    inspect_polyhedra_degeneration ) );
    }
} // namespace geode
