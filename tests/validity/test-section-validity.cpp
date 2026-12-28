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

#include <geode/basic/assert.hpp>
#include <geode/basic/logger.hpp>

#include <geode/geometry/point.hpp>

#include <geode/mesh/builder/surface_mesh_builder.hpp>
#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/builder/section_builder.hpp>
#include <geode/model/representation/core/section.hpp>
#include <geode/model/representation/io/section_input.hpp>

#include <geode/inspector/validity/object_validity.hpp>
#include <geode/inspector/validity/section_validity.hpp>

void check_section()
{
    const auto model_section = geode::load_one(
        geode::load_section(
            absl::StrCat( geode::DATA_PATH, "vertical_lines.og_sctn" ) ),
        absl::StrCat( geode::DATA_PATH, "vertical_lines.og_sctn" ) );
    const auto invalidities = geode::is_section_valid( model_section );

    geode::OpenGeodeInspectorValidityException::test(
        invalidities.nb_issues() == 0, "vertical_lines has ",
        invalidities.nb_issues(), " issues instead of 0." );
}

void check_mobius_strip()
{
    geode::Section model;
    geode::SectionBuilder builder{ model };
    const auto& surface = model.surface( builder.add_surface() );
    const auto mesh_builder = builder.surface_mesh_builder( surface );
    mesh_builder->create_point( geode::Point2D{ { 0, 0 } } );
    mesh_builder->create_point( geode::Point2D{ { 0, 1 } } );
    mesh_builder->create_point( geode::Point2D{ { 1, 0 } } );
    mesh_builder->create_point( geode::Point2D{ { 1, 1 } } );
    mesh_builder->create_point( geode::Point2D{ { 2, 0 } } );
    mesh_builder->create_point( geode::Point2D{ { 2, 1 } } );
    mesh_builder->create_polygon( { 0, 1, 2 } );
    mesh_builder->create_polygon( { 1, 3, 2 } );
    mesh_builder->create_polygon( { 2, 3, 4 } );
    mesh_builder->create_polygon( { 3, 5, 4 } );
    mesh_builder->create_polygon( { 4, 5, 1 } );
    mesh_builder->create_polygon( { 5, 0, 1 } );
    const auto validity = geode::is_section_valid( model );
    geode::OpenGeodeInspectorValidityException::test(
        absl::StrContains( validity.string(), "Mobius strip" ),
        "The Mobius strip should be an invalidity: ", validity.string() );
}

int main()
{
    try
    {
        geode::OpenGeodeInspectorValidityLibrary::initialize();
        geode::Logger::set_level( geode::Logger::LEVEL::trace );
        check_section();
        check_mobius_strip();

        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}