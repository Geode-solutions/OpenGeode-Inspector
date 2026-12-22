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

#include <geode/model/representation/core/brep.hpp>
#include <geode/model/representation/core/section.hpp>
#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/inspection/criterion/colocation/component_meshes_colocation.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    template < typename Model >
    void do_define_component_meshes_colocation(
        pybind11::module& module, const std::string& model_name )
    {
        using ComponentMeshesColocation = ComponentMeshesColocation< Model >;
        const auto name =
            absl::StrCat( model_name, "ComponentMeshesColocation" );
        pybind11::class_< ComponentMeshesColocation >(
            module, name.c_str(), DOC( ComponentMeshesColocation ) )
            .def( pybind11::init< const Model& >(), pybind11::arg( "model" ),
                pybind11::keep_alive< 1, 2 >(),
                absl::StrCat(
                    DOC( ComponentMeshesColocation, ComponentMeshesColocation ),
                    ". The inspector keeps the ", model_name, " alive" )
                    .c_str() )
            .def( "inspect_meshes_point_colocations",
                &ComponentMeshesColocation::inspect_meshes_point_colocations,
                ReleaseGil(),
                DOC( ComponentMeshesColocation,
                    inspect_meshes_point_colocations ) );
    }

    void define_models_meshes_colocation( pybind11::module& module )
    {
        auto result =
            define_inspection_result< MeshesColocationInspectionResult >(
                module, "MeshesColocationInspectionResult",
                DOC( MeshesColocationInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result, MeshesColocationInspectionResult,
            colocated_points_groups,
            DOC( MeshesColocationInspectionResult, colocated_points_groups ) );

        do_define_component_meshes_colocation< Wire >( module, "Wire" );
        do_define_component_meshes_colocation< Section >( module, "Section" );
        do_define_component_meshes_colocation< BRep >( module, "BRep" );
    }
} // namespace geode
