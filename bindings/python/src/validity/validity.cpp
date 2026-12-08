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

#include <pybind11/iostream.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <geode/bindings/python/common.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

#include "brep_validity.hpp"
#include "edgedcurve_validity.hpp"
#include "object_validity.hpp"
#include "pointset_validity.hpp"
#include "section_validity.hpp"
#include "solid_validity.hpp"
#include "surface_validity.hpp"
#include "wire_validity.hpp"

PYBIND11_MODULE( opengeode_inspector_py_validity, module )
{
    module.doc() =
        "Validity of the meshes and models of OpenGeode: the is_*_valid "
        "functions (is_brep_valid, is_surface_valid3D...) run the complete "
        "inspection of an object and return an ObjectValidity, which is True "
        "when the object has no issue and reports the issues otherwise. Call "
        "OpenGeodeInspectorValidityLibrary.initialize() before using the "
        "module.";
    geode::import_binding_dependency( module, "opengeode" );
    pybind11::class_< geode::OpenGeodeInspectorValidityLibrary >( module,
        "OpenGeodeInspectorValidityLibrary",
        "Initialization of the validity module" )
        .def_static( "initialize",
            &geode::OpenGeodeInspectorValidityLibrary::initialize,
            "Initialize the validity library, and OpenGeodeModelLibrary with "
            "it. Calling it again has no effect" );
    geode::define_object_validity( module );
    geode::define_brep_validity( module );
    geode::define_edged_curve_validity( module );
    geode::define_point_set_validity( module );
    geode::define_section_validity( module );
    geode::define_solid_mesh_validity( module );
    geode::define_surface_mesh_validity( module );
    geode::define_wire_validity( module );
    geode::document_missing_constructors( module );
}
