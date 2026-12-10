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

#include <geode/geometry/point.hpp>

#include <geode/mesh/builder/edged_curve_builder.hpp>
#include <geode/mesh/core/edged_curve.hpp>

#include <geode/model/mixin/core/line.hpp>
#include <geode/model/representation/builder/wire_builder.hpp>
#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/inspection/wire_inspector.hpp>

#include "../wire_fixtures.hpp"

namespace
{
    void check_nb_issues( std::string_view label,
        geode::index_t nb_issues,
        geode::index_t expected )
    {
        geode::OpenGeodeInspectorInspectionException::test(
            nb_issues == expected, "[", label, "] ", nb_issues,
            " issues instead of ", expected, "." );
    }

    void check_valid_wire()
    {
        const auto wire = wire_fixtures::valid_wire();
        const geode::WireInspector inspector{ wire };
        const auto result = inspector.inspect_wire();
        check_nb_issues( "valid wire", result.nb_issues(), 0 );
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.wire_topology_is_valid(),
            "[valid wire] The topology should be valid." );
        geode::OpenGeodeInspectorInspectionException::test(
            result.inspection_type() == "Wire inspection",
            "[valid wire] Wrong inspection type." );
    }

    void check_branching_wire()
    {
        const auto wire = wire_fixtures::branching_wire();
        const geode::WireInspector inspector{ wire };
        const auto result = inspector.inspect_wire();
        const auto& topology = result.topology;
        check_nb_issues( "branching wire: Corners with more than two Lines",
            topology.corners.corners_incident_to_more_than_two_lines
                .nb_issues(),
            1 );
        check_nb_issues( "branching wire: vertices with more than two edges",
            topology.lines.unique_vertices_linked_to_more_than_two_line_edges
                .nb_issues(),
            1 );
        check_nb_issues( "branching wire: connected",
            topology.disconnected_chains.nb_issues(), 0 );
        check_nb_issues(
            "branching wire: meshes", result.meshes.nb_issues(), 0 );
        geode::OpenGeodeInspectorInspectionException::test(
            !inspector.wire_topology_is_valid(),
            "[branching wire] The topology should not be valid." );
        geode::OpenGeodeInspectorInspectionException::test(
            absl::StrContains( result.string(), "incident to 3 Lines" ),
            "[branching wire] Wrong message: ", result.string() );
    }

    void check_disconnected_wire()
    {
        const auto wire = wire_fixtures::disconnected_wire();
        const geode::WireInspector inspector{ wire };
        const auto result = inspector.inspect_wire();
        check_nb_issues( "disconnected wire", result.nb_issues(), 1 );
        check_nb_issues( "disconnected wire: chains",
            result.topology.disconnected_chains.nb_issues(), 1 );
        geode::OpenGeodeInspectorInspectionException::test(
            !inspector.wire_is_connected()
                && !inspector.wire_topology_is_valid(),
            "[disconnected wire] The Wire should not be connected." );
    }

    void check_degenerated_edge_wire()
    {
        const auto wire = wire_fixtures::degenerated_edge_wire();
        const geode::WireInspector inspector{ wire };
        const auto result = inspector.inspect_wire();
        check_nb_issues( "degenerated edge wire: degenerated edges",
            result.meshes.meshes_degenerations.degenerated_edges.nb_issues(),
            1 );
        check_nb_issues(
            "degenerated edge wire: topology", result.topology.nb_issues(), 0 );
    }

    void check_branching_line_mesh()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        wire_fixtures::add_single_line_chain( wire, builder );
        const auto& line = wire.line( ( *wire.lines().begin() ).id() );
        auto line_builder = builder.line_mesh_builder( line );
        // A third edge on the vertex 0 of the Line
        line_builder->create_point( geode::Point1D{ { 2. } } );
        builder.set_unique_vertex(
            { line.component_id(), 2 }, builder.create_unique_vertex() );
        line_builder->create_edge( 0, 2 );
        line_builder->create_point( geode::Point1D{ { 3. } } );
        builder.set_unique_vertex(
            { line.component_id(), 3 }, builder.create_unique_vertex() );
        line_builder->create_edge( 0, 3 );
        const geode::WireInspector inspector{ wire };
        const auto result = inspector.inspect_wire();
        check_nb_issues( "branching line mesh: branching vertices",
            result.meshes.meshes_branching.nb_issues(), 1 );
        geode::OpenGeodeInspectorInspectionException::test(
            absl::StrContains( result.string(), "3 edges around it" ),
            "[branching line mesh] Wrong message: ", result.string() );
    }
} // namespace

int main()
{
    try
    {
        geode::OpenGeodeInspectorInspectionLibrary::initialize();
        geode::Logger::set_level( geode::Logger::LEVEL::trace );
        check_valid_wire();
        check_branching_wire();
        check_disconnected_wire();
        check_degenerated_edge_wire();
        check_branching_line_mesh();

        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
