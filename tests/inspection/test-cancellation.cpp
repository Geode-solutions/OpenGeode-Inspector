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

#include <atomic>
#include <memory>
#include <string>

#include <geode/basic/assert.hpp>
#include <geode/basic/cancellation.hpp>
#include <geode/basic/logger.hpp>
#include <geode/basic/logger_client.hpp>
#include <geode/basic/logger_manager.hpp>

#include <geode/model/representation/builder/brep_builder.hpp>
#include <geode/model/representation/core/brep.hpp>
#include <geode/model/representation/io/brep_input.hpp>

#include <geode/inspector/inspection/brep_inspector.hpp>
#include <geode/inspector/inspection/criterion/colocation/unique_vertices_colocation.hpp>

namespace
{
    // Message logged while the inspector prepares the intersections
    // inspection of a model having a component with an empty mesh
    constexpr auto TRIGGER_MESSAGE = "components have empty meshes";

    std::atomic< bool > armed{ false };
    std::atomic< bool > triggered{ false };

    // Requests the cancellation on the trigger message, as a host would do
    // from its own logger client
    class CancellingLoggerClient : public geode::LoggerClient
    {
    public:
        void trace( const std::string& /*unused*/ ) override {}
        void debug( const std::string& message ) override
        {
            if( armed && message.find( TRIGGER_MESSAGE ) != std::string::npos )
            {
                triggered = true;
                geode::Cancellation::request();
            }
        }
        void info( const std::string& /*unused*/ ) override {}
        void warning( const std::string& /*unused*/ ) override {}
        void error( const std::string& /*unused*/ ) override {}
        void critical( const std::string& /*unused*/ ) override {}
    };

    geode::BRep load_model_with_empty_surface()
    {
        const auto filename =
            absl::StrCat( geode::DATA_PATH, "model_A1.og_brep" );
        auto brep = geode::load_one( geode::load_brep( filename ), filename );
        geode::BRepBuilder builder{ brep };
        [[maybe_unused]] const auto& surface_id = builder.add_surface();
        return brep;
    }

    geode::index_t inspect( const geode::BRep& brep )
    {
        const geode::BRepInspector inspector{ brep };
        return inspector.inspect_brep().nb_issues();
    }
} // namespace

void test_inspection_without_request( const geode::BRep& brep )
{
    const auto nb_issues = inspect( brep );
    geode::index_t nb_issues_in_scope{ 0 };
    {
        const geode::CancellationScope scope;
        nb_issues_in_scope = inspect( brep );
    }
    geode::OpenGeodeInspectorInspectionException::test(
        nb_issues == nb_issues_in_scope,
        "[Test] Inspection in a scope without request should give the same "
        "issues" );
}

void test_cancelled_inspection( const geode::BRep& brep )
{
    bool cancelled{ false };
    try
    {
        const geode::CancellationScope scope;
        // The trigger message is logged at debug level
        const geode::detail::ScopedLoggerLevel scoped_level{
            geode::Logger::LEVEL::debug
        };
        armed = true;
        [[maybe_unused]] const auto nb_issues = inspect( brep );
    }
    catch( const geode::OperationCancelled& )
    {
        cancelled = true;
    }
    armed = false;
    geode::OpenGeodeInspectorInspectionException::test(
        triggered, "[Test] Trigger message should have been logged" );
    geode::OpenGeodeInspectorInspectionException::test(
        cancelled, "[Test] BRep inspection should have been cancelled" );
}

void test_cancelled_unique_vertices_inspection( const geode::BRep& brep )
{
    const auto expected = geode::UniqueVerticesColocation< geode::BRep >{ brep }
                              .inspect_unique_vertices();
    // The colocated groups come from the unique vertices point set: an
    // empty point set kept after a cancelled build would lose them
    geode::OpenGeodeInspectorInspectionException::test(
        expected.colocated_unique_vertices_groups.nb_issues() > 0,
        "[Test] The model should have colocated unique vertices" );
    // The unique vertices point set is built on first use: a cancelled
    // build keeps nothing and the next call builds it again
    const geode::UniqueVerticesColocation< geode::BRep > inspector{ brep };
    bool cancelled{ false };
    try
    {
        const geode::CancellationScope scope;
        geode::Cancellation::request();
        [[maybe_unused]] const auto result =
            inspector.inspect_unique_vertices();
    }
    catch( const geode::OperationCancelled& )
    {
        cancelled = true;
    }
    geode::OpenGeodeInspectorInspectionException::test( cancelled,
        "[Test] Unique vertices inspection should have been cancelled" );
    const auto result = inspector.inspect_unique_vertices();
    geode::OpenGeodeInspectorInspectionException::test(
        result.colocated_unique_vertices_groups.issues()
                == expected.colocated_unique_vertices_groups.issues()
            && result.unique_vertices_linked_to_different_points.issues()
                   == expected.unique_vertices_linked_to_different_points
                       .issues(),
        "[Test] Unique vertices inspection should succeed after a "
        "cancelled one, with the same issues" );
}

int main()
{
    try
    {
        geode::OpenGeodeInspectorInspectionLibrary::initialize();
        geode::LoggerManager::register_client(
            std::make_unique< CancellingLoggerClient >() );
        const auto brep = load_model_with_empty_surface();
        test_inspection_without_request( brep );
        test_cancelled_inspection( brep );
        test_cancelled_unique_vertices_inspection( brep );

        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
