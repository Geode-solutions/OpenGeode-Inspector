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

#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/inspection/wire_inspector.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_wire_inspector( pybind11::module& module )
    {
        auto result = define_inspection_result< WireInspectionResult >(
            module, "WireInspectionResult", DOC( WireInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result, WireInspectionResult, meshes,
            DOC( WireInspectionResult, meshes ) );
        INSPECTION_RESULT_MEMBER( result, WireInspectionResult, topology,
            DOC( WireInspectionResult, topology ) );

        pybind11::class_< WireInspector, WireMeshesInspector,
            WireTopologyInspector >( module, "WireInspector",
            pybind11::dynamic_attr(), DOC( WireInspector ) )
            .def( pybind11::init< const Wire& >(), pybind11::arg( "wire" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(), ReleaseGil(),
                DOC( WireInspector,
                    WireInspector ) ". The inspector keeps the Wire alive" )
            .def( "inspect_wire", &WireInspector::inspect_wire, ReleaseGil(),
                DOC( WireInspector, inspect_wire ) );

        module.def(
            "inspect_wire",
            []( const Wire& wire ) {
                const WireInspector inspector{ wire };
                return inspector.inspect_wire();
            },
            pybind11::arg( "wire" ), ReleaseGil(),
            "Inspect the Wire with a WireInspector and return the "
            "WireInspectionResult" );
    }
} // namespace geode
