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

#include <geode/tests_config.hpp>

#include <absl/strings/match.h>

#include <geode/basic/logger.hpp>

#include <geode/geometry/point.hpp>

#include <geode/mesh/builder/surface_mesh_builder.hpp>
#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/builder/brep_builder.hpp>
#include <geode/model/representation/core/brep.hpp>
#include <geode/model/representation/io/brep_input.hpp>

#include <geode/inspector/validity/brep_validity.hpp>
#include <geode/inspector/validity/object_validity.hpp>

void check_model_a1()
{
    const auto model_brep = geode::load_one(
        geode::load_brep(
            absl::StrCat( geode::DATA_PATH, "model_A1.og_brep" ) ),
        absl::StrCat( geode::DATA_PATH, "model_A1.og_brep" ) );
    const auto invalidities = geode::is_brep_valid( model_brep );
    // geode::Logger::debug( "model_A1 invalidities: \n", invalidities.string()
    // );
    geode::OpenGeodeInspectorValidityException::test(
        invalidities.nb_issues() == 8, "model_A1 has ",
        invalidities.nb_issues(), " issues instead of 8." );
}

void check_model_a1_valid()
{
    const auto model_brep = geode::load_one(
        geode::load_brep(
            absl::StrCat( geode::DATA_PATH, "model_A1_valid.og_brep" ) ),
        absl::StrCat( geode::DATA_PATH, "model_A1_valid.og_brep" ) );
    const auto invalidities = geode::is_brep_valid( model_brep );
    // geode::Logger::debug(
    //     "model_A1_valid invalidities: \n", invalidities.string() );
    geode::OpenGeodeInspectorValidityException::test(
        invalidities.nb_issues() == 8, "model_A1_valid has ",
        invalidities.nb_issues(), " issues instead of 8." );
}

void check_model_mss()
{
    const auto model_brep = geode::load_one(
        geode::load_brep( absl::StrCat( geode::DATA_PATH, "mss.og_brep" ) ),
        absl::StrCat( geode::DATA_PATH, "mss.og_brep" ) );
    const auto invalidities = geode::is_brep_valid( model_brep );
    // geode::Logger::debug( "model mss invalidities: \n", invalidities.string()
    // );
    geode::OpenGeodeInspectorValidityException::test(
        invalidities.nb_issues() == 4, "model_mss has ",
        invalidities.nb_issues(), " issues instead of 4." );
}

void check_model_D()
{
    const auto model_brep = geode::load_one(
        geode::load_brep( absl::StrCat( geode::DATA_PATH, "model_D.og_brep" ) ),
        absl::StrCat( geode::DATA_PATH, "model_D.og_brep" ) );
    const auto invalidities = geode::is_brep_valid( model_brep );
    // geode::Logger::debug( "model_D invalidities: \n", invalidities.string()
    // );
    geode::OpenGeodeInspectorValidityException::test(
        invalidities.nb_issues() == 0, "model_D has ", invalidities.nb_issues(),
        " issues instead of 0." );
}

void check_wrong_bsurfaces_model()
{
    const auto model_brep =
        geode::load_one( geode::load_brep( absl::StrCat( geode::DATA_PATH,
                             "wrong_boundary_surface_model.og_brep" ) ),
            absl::StrCat(
                geode::DATA_PATH, "wrong_boundary_surface_model.og_brep" ) );
    const auto invalidities = geode::is_brep_valid( model_brep );
    // geode::Logger::debug( "wrong_boundary_surface_model invalidities: \n",
    //     invalidities.string() );
    geode::OpenGeodeInspectorValidityException::test(
        invalidities.nb_issues() == 3, "wrong_boundary_surface_model has ",
        invalidities.nb_issues(), " issues instead of 3." );
}

void check_segmented_cube()
{
    const auto model_brep = geode::load_one(
        geode::load_brep(
            absl::StrCat( geode::DATA_PATH, "cube_segmented.og_brep" ) ),
        absl::StrCat( geode::DATA_PATH, "cube_segmented.og_brep" ) );
    const auto invalidities = geode::is_brep_valid( model_brep );
    // geode::Logger::debug(
    //     "cube_segmented invalidities: \n", invalidities.string() );
    geode::OpenGeodeInspectorValidityException::test(
        invalidities.nb_issues() == 0, "cube_segmented has ",
        invalidities.nb_issues(), " issues instead of 0." );
}

void check_mobius_strip()
{
    geode::BRep model;
    geode::BRepBuilder builder{ model };
    const auto& surface = model.surface( builder.add_surface() );
    const auto mesh_builder = builder.surface_mesh_builder( surface );
    mesh_builder->create_point( geode::Point3D{ { 0, 0, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 0, 0, 10 } } );
    mesh_builder->create_point( geode::Point3D{ { 10, 0, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 10, 0, 10 } } );
    mesh_builder->create_point( geode::Point3D{ { 5, 10, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 5, 10, 10 } } );
    mesh_builder->create_polygon( { 0, 1, 2 } );
    mesh_builder->create_polygon( { 1, 3, 2 } );
    mesh_builder->create_polygon( { 2, 3, 4 } );
    mesh_builder->create_polygon( { 3, 5, 4 } );
    mesh_builder->create_polygon( { 4, 5, 1 } );
    mesh_builder->create_polygon( { 5, 0, 1 } );
    const auto validity = geode::is_brep_valid( model );
    geode::OpenGeodeInspectorValidityException::test(
        absl::StrContains( validity.string(), "Mobius strip" ),
        "The Mobius strip should be an invalidity: ", validity.string() );
}

int main()
{
    try
    {
        geode::OpenGeodeInspectorValidityLibrary::initialize();
        geode::Logger::set_level( geode::Logger::LEVEL::debug );
        check_model_a1();
        check_model_a1_valid();
        check_model_mss();
        check_model_D();
        check_wrong_bsurfaces_model();
        check_segmented_cube();
        check_mobius_strip();
        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
