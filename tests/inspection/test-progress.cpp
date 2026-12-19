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

#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <absl/algorithm/container.h>
#include <absl/time/time.h>

#include <geode/basic/assert.hpp>
#include <geode/basic/logger.hpp>
#include <geode/basic/progress_logger.hpp>
#include <geode/basic/progress_logger_client.hpp>
#include <geode/basic/progress_logger_manager.hpp>
#include <geode/basic/progress_operation.hpp>

#include <geode/geometry/point.hpp>

#include <geode/mesh/builder/edged_curve_builder.hpp>
#include <geode/mesh/builder/tetrahedral_solid_builder.hpp>
#include <geode/mesh/builder/triangulated_surface_builder.hpp>
#include <geode/mesh/core/edged_curve.hpp>
#include <geode/mesh/core/tetrahedral_solid.hpp>
#include <geode/mesh/core/triangulated_surface.hpp>

#include <geode/model/representation/core/brep.hpp>
#include <geode/model/representation/core/section.hpp>
#include <geode/model/representation/io/brep_input.hpp>
#include <geode/model/representation/io/section_input.hpp>

#include <geode/inspector/inspection/brep_inspector.hpp>
#include <geode/inspector/inspection/edgedcurve_inspector.hpp>
#include <geode/inspector/inspection/section_inspector.hpp>
#include <geode/inspector/inspection/solid_inspector.hpp>
#include <geode/inspector/inspection/surface_inspector.hpp>
#include <geode/inspector/inspection/wire_inspector.hpp>

#include "../wire_fixtures.hpp"

namespace
{
    class RecordingClient : public geode::ProgressLoggerClient
    {
    public:
        static std::vector< geode::ProgressOperation > take()
        {
            const std::lock_guard< std::mutex > locking{ mutex() };
            auto result = std::move( operations() );
            operations().clear();
            return result;
        }

        static std::vector< geode::uuid > take_failed()
        {
            const std::lock_guard< std::mutex > locking{ mutex() };
            auto result = std::move( failed_loggers() );
            failed_loggers().clear();
            return result;
        }

    private:
        static std::vector< geode::uuid >& failed_loggers()
        {
            static std::vector< geode::uuid > loggers;
            return loggers;
        }

        static std::mutex& mutex()
        {
            static std::mutex mutex;
            return mutex;
        }

        static std::vector< geode::ProgressOperation >& operations()
        {
            static std::vector< geode::ProgressOperation > operations;
            return operations;
        }

        void start( const geode::uuid& /*progress_logger_id*/,
            geode::Logger::LEVEL /*level*/,
            const std::string& /*message*/,
            geode::index_t /*nb_steps*/ ) override
        {
        }

        void update( const geode::uuid& /*progress_logger_id*/,
            geode::Logger::LEVEL /*level*/,
            geode::index_t /*current_step*/,
            geode::index_t /*nb_steps*/ ) override
        {
        }

        void completed( const geode::uuid& /*progress_logger_id*/,
            geode::Logger::LEVEL /*level*/ ) override
        {
        }

        void failed( const geode::uuid& progress_logger_id,
            geode::Logger::LEVEL /*level*/ ) override
        {
            const std::lock_guard< std::mutex > locking{ mutex() };
            failed_loggers().push_back( progress_logger_id );
        }

        void operation_update(
            const geode::ProgressOperation& operation ) override
        {
            const std::lock_guard< std::mutex > locking{ mutex() };
            operations().push_back( operation );
        }
    };

    // Sends every operation update while alive, and forgets the updates
    // recorded before it
    class EveryOperationEvent
    {
    public:
        EveryOperationEvent()
        {
            geode::ProgressLoggerManager::set_operation_refresh_interval(
                absl::ZeroDuration() );
            RecordingClient::take();
            RecordingClient::take_failed();
        }

        ~EveryOperationEvent()
        {
            geode::ProgressLoggerManager::set_operation_refresh_interval(
                absl::Seconds( 1 ) );
        }

        EveryOperationEvent( const EveryOperationEvent& ) = delete;
        EveryOperationEvent& operator=( const EveryOperationEvent& ) = delete;
        EveryOperationEvent( EveryOperationEvent&& ) = delete;
        EveryOperationEvent& operator=( EveryOperationEvent&& ) = delete;
    };

    bool lists_logger(
        const geode::ProgressOperation& operation, std::string_view message )
    {
        return absl::c_any_of(
            operation.loggers, [&message]( const geode::ProgressNode& node ) {
                return node.message == message;
            } );
    }

    constexpr auto TEST_OPERATION = "Test operation";

    /*
     * Runs the inspection under a root opened by the test, as a host would,
     * then checks that the recorded updates belong to this single operation,
     * with a running snapshot listing the inspection logger and each of the
     * given nested loggers, and a completed update with fraction 1.
     */
    void check_inspection_progress( const std::function< void() >& inspect,
        const std::vector< std::string_view >& nested_messages )
    {
        const EveryOperationEvent every_event;
        {
            geode::ProgressLogger operation{ geode::ProgressLogger::root,
                geode::Logger::LEVEL::info, TEST_OPERATION, 1 };
            inspect();
            operation.increment();
        }
        const auto operations = RecordingClient::take();
        // Every logger of the inspection must reach its number of steps
        geode::OpenGeodeInspectorInspectionException::test(
            RecordingClient::take_failed().empty(), "[Test] Inspection ",
            nested_messages.front(), " should not end any logger as failed" );
        std::optional< geode::uuid > operation_id;
        std::vector< bool > has_nested( nested_messages.size(), false );
        for( const auto& operation : operations )
        {
            if( operation.status != geode::PROGRESS_STATUS::running
                || operation.loggers.empty()
                || operation.loggers.front().message != TEST_OPERATION )
            {
                continue;
            }
            operation_id = operation.id;
            for( const auto n : geode::Indices{ nested_messages } )
            {
                has_nested[n] =
                    has_nested[n]
                    || lists_logger( operation, nested_messages[n] );
            }
        }
        geode::OpenGeodeInspectorInspectionException::test(
            operation_id.has_value(), "[Test] No running test operation" );
        for( const auto n : geode::Indices{ nested_messages } )
        {
            geode::OpenGeodeInspectorInspectionException::test( has_nested[n],
                "[Test] Progress operation should list ", nested_messages[n] );
        }
        geode::OpenGeodeInspectorInspectionException::test(
            absl::c_all_of( operations,
                [&operation_id]( const geode::ProgressOperation& operation ) {
                    return operation.id == operation_id.value();
                } ),
            "[Test] Inspection ", nested_messages.front(),
            " should report in the test operation only" );
        const auto completed = absl::c_any_of(
            operations, [&operation_id]( const auto& operation ) {
                return operation.id == operation_id.value()
                       && operation.status == geode::PROGRESS_STATUS::completed
                       && operation.fraction == 1.;
            } );
        geode::OpenGeodeInspectorInspectionException::test( completed,
            "[Test] Progress operation of ", nested_messages.front(),
            " should complete with fraction 1" );
    }
} // namespace

void test_brep_progress()
{
    const auto filename = absl::StrCat( geode::DATA_PATH, "model_A1.og_brep" );
    const auto brep = geode::load_one( geode::load_brep( filename ), filename );
    const geode::BRepInspector inspector{ brep };
    check_inspection_progress(
        [&inspector] {
            [[maybe_unused]] const auto result = inspector.inspect_brep();
        },
        { "Inspecting BRep", "Inspecting BRep meshes",
            "Inspecting BRep topology", "Intersecting surfaces" } );
    check_inspection_progress(
        [&inspector] {
            [[maybe_unused]] const auto result =
                inspector.inspect_brep_meshes();
        },
        { "Inspecting BRep meshes", "Inspecting BRep meshes adjacencies" } );
    check_inspection_progress(
        [&inspector] {
            [[maybe_unused]] const auto result =
                inspector.inspect_brep_topology();
        },
        { "Inspecting BRep topology", "Inspecting corners topology" } );
}

void test_section_progress()
{
    const auto filename =
        absl::StrCat( geode::DATA_PATH, "vertical_lines.og_sctn" );
    const auto section =
        geode::load_one( geode::load_section( filename ), filename );
    const geode::SectionInspector inspector{ section };
    check_inspection_progress(
        [&inspector] {
            [[maybe_unused]] const auto result = inspector.inspect_section();
        },
        { "Inspecting Section", "Inspecting Section meshes",
            "Inspecting Section topology" } );
    check_inspection_progress(
        [&inspector] {
            [[maybe_unused]] const auto result =
                inspector.inspect_section_meshes();
        },
        { "Inspecting Section meshes" } );
    check_inspection_progress(
        [&inspector] {
            [[maybe_unused]] const auto result =
                inspector.inspect_section_topology();
        },
        { "Inspecting Section topology" } );
}

void test_wire_progress()
{
    const auto wire = wire_fixtures::valid_wire();
    const geode::WireInspector inspector{ wire };
    check_inspection_progress(
        [&inspector] {
            [[maybe_unused]] const auto result = inspector.inspect_wire();
        },
        { "Inspecting Wire", "Inspecting Wire meshes",
            "Inspecting Wire topology" } );
    check_inspection_progress(
        [&inspector] {
            [[maybe_unused]] const auto result =
                inspector.inspect_wire_meshes();
        },
        { "Inspecting Wire meshes" } );
    check_inspection_progress(
        [&inspector] {
            [[maybe_unused]] const auto result =
                inspector.inspect_wire_topology();
        },
        { "Inspecting Wire topology" } );
}

void test_solid_progress()
{
    auto solid = geode::TetrahedralSolid3D::create();
    auto builder = geode::TetrahedralSolidBuilder3D::create( *solid );
    builder->create_point( geode::Point3D{ { 0., 0., 0. } } );
    builder->create_point( geode::Point3D{ { 1., 0., 0. } } );
    builder->create_point( geode::Point3D{ { 0., 1., 0. } } );
    builder->create_point( geode::Point3D{ { 0., 0., 1. } } );
    builder->create_tetrahedron( { 0, 1, 2, 3 } );
    const geode::SolidMeshInspector3D inspector{ *solid };
    check_inspection_progress(
        [&inspector] {
            [[maybe_unused]] const auto result = inspector.inspect_solid();
        },
        { "Inspecting solid", "Degenerated polyhedra" } );
}

void test_surface_progress()
{
    auto surface = geode::TriangulatedSurface3D::create();
    auto builder = geode::TriangulatedSurfaceBuilder3D::create( *surface );
    builder->create_point( geode::Point3D{ { 0., 0., 0. } } );
    builder->create_point( geode::Point3D{ { 1., 0., 0. } } );
    builder->create_point( geode::Point3D{ { 0., 1., 0. } } );
    builder->create_triangle( { 0, 1, 2 } );
    const geode::SurfaceMeshInspector3D inspector{ *surface };
    check_inspection_progress(
        [&inspector] {
            [[maybe_unused]] const auto result = inspector.inspect_surface();
        },
        { "Inspecting surface", "Intersecting elements" } );
}

void test_edged_curve_progress()
{
    auto curve = geode::EdgedCurve3D::create();
    auto builder = geode::EdgedCurveBuilder3D::create( *curve );
    builder->create_point( geode::Point3D{ { 0., 0., 0. } } );
    builder->create_point( geode::Point3D{ { 1., 0., 0. } } );
    builder->create_edge( 0, 1 );
    const geode::EdgedCurveInspector3D inspector{ *curve };
    check_inspection_progress(
        [&inspector] {
            [[maybe_unused]] const auto result =
                inspector.inspect_edged_curve();
        },
        { "Inspecting edged curve", "Branching vertices" } );
}

int main()
{
    try
    {
        geode::OpenGeodeInspectorInspectionLibrary::initialize();
        geode::ProgressLoggerManager::register_client(
            std::make_unique< RecordingClient >() );
        test_brep_progress();
        test_section_progress();
        test_wire_progress();
        test_solid_progress();
        test_surface_progress();
        test_edged_curve_progress();

        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
