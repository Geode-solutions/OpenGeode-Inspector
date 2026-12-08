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

#include <absl/strings/match.h>

#include <geode/basic/assert.hpp>
#include <geode/basic/logger.hpp>

#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/validity/object_validity.hpp>
#include <geode/inspector/validity/wire_validity.hpp>

#include "../wire_fixtures.hpp"

namespace
{
    void check_invalid( std::string_view label,
        const geode::Wire& wire,
        std::string_view expected_text )
    {
        const auto invalidities = geode::is_wire_valid( wire );
        geode::OpenGeodeInspectorValidityException::test(
            invalidities.nb_issues() != 0, "[", label,
            "] The Wire should not be valid." );
        for( const auto& invalidity : invalidities.invalidities )
        {
            if( absl::StrContains( invalidity, expected_text ) )
            {
                return;
            }
        }
        geode::OpenGeodeInspectorValidityException::test( false, "[", label,
            "] No invalidity mentions \"", expected_text, "\"." );
    }

    void check_valid_wire()
    {
        for( const auto& wire : { wire_fixtures::closed_loop_wire_one_vertex(),
                 wire_fixtures::closed_loop_wire_two_vertices() } )
        {
            geode::OpenGeodeInspectorValidityException::test(
                geode::is_wire_valid( wire ).nb_issues() == 0,
                "A closed loop Wire should be valid." );
        }
        // No unique vertex: no issue reported, as for Section
        geode::OpenGeodeInspectorValidityException::test(
            geode::is_wire_valid( geode::Wire{} ).nb_issues() == 0,
            "An empty Wire has no issue." );
        const auto invalidities =
            geode::is_wire_valid( wire_fixtures::valid_wire() );
        geode::OpenGeodeInspectorValidityException::test(
            invalidities.nb_issues() == 0, "A valid wire has ",
            invalidities.nb_issues(), " issues instead of 0." );
    }
} // namespace

int main()
{
    try
    {
        geode::OpenGeodeInspectorValidityLibrary::initialize();
        geode::Logger::set_level( geode::Logger::LEVEL::trace );
        check_valid_wire();
        check_invalid( "branching", wire_fixtures::branching_wire(),
            "incident to 3 Lines" );
        check_invalid( "disconnected", wire_fixtures::disconnected_wire(),
            "not connected to the first chain" );
        check_invalid( "degenerated edge",
            wire_fixtures::degenerated_edge_wire(), "degenerated edges" );

        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
