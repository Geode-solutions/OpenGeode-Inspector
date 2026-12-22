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

#include <absl/strings/str_cat.h>

#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/inspector/inspection/criterion/degeneration/surface_degeneration.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    template < index_t dimension >
    void do_define_surface_degeneration( pybind11::module& module )
    {
        using SurfaceMesh = SurfaceMesh< dimension >;
        using SurfaceMeshDegeneration = SurfaceMeshDegeneration< dimension >;
        const auto name =
            absl::StrCat( "SurfaceMeshDegeneration", dimension, "D" );
        pybind11::class_< SurfaceMeshDegeneration >(
            module, name.c_str(), DOC( SurfaceMeshDegeneration ) )
            .def( pybind11::init< const SurfaceMesh& >(),
                pybind11::arg( "mesh" ), pybind11::keep_alive< 1, 2 >(),
                DOC( SurfaceMeshDegeneration,
                    SurfaceMeshDegeneration ) ". The inspector keeps the mesh "
                                              "alive" )
            .def( "is_mesh_degenerated",
                &SurfaceMeshDegeneration::is_mesh_degenerated, ReleaseGil(),
                DOC( SurfaceMeshDegeneration, is_mesh_degenerated ) )
            .def( "small_edges", &SurfaceMeshDegeneration::small_edges,
                pybind11::arg( "threshold" ), ReleaseGil(),
                DOC( SurfaceMeshDegeneration, small_edges ) )
            .def( "degenerated_edges",
                &SurfaceMeshDegeneration::degenerated_edges, ReleaseGil(),
                DOC( SurfaceMeshDegeneration, degenerated_edges ) )
            .def( "small_height_polygons",
                &SurfaceMeshDegeneration::small_height_polygons,
                pybind11::arg( "threshold" ), ReleaseGil(),
                DOC( SurfaceMeshDegeneration, small_height_polygons ) )
            .def( "degenerated_polygons",
                &SurfaceMeshDegeneration::degenerated_polygons, ReleaseGil(),
                DOC( SurfaceMeshDegeneration, degenerated_polygons ) );
    }

    void define_surface_degeneration( pybind11::module& module )
    {
        do_define_surface_degeneration< 2 >( module );
        do_define_surface_degeneration< 3 >( module );
    }
} // namespace geode
