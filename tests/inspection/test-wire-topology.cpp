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
#include <geode/basic/attribute_manager.hpp>
#include <geode/basic/logger.hpp>
#include <geode/basic/variable_attribute.hpp>

#include <geode/geometry/point.hpp>

#include <geode/mesh/core/point_set.hpp>

#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/representation/builder/wire_builder.hpp>
#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/inspection/topology/wire_topology.hpp>

#include "../wire_fixtures.hpp"

namespace
{
    bool has_message( const geode::InspectionIssues< geode::index_t >& issues,
        std::string_view text )
    {
        return absl::StrContains( issues.string(), text );
    }

    void check_valid_topology()
    {
        const auto wire = wire_fixtures::valid_wire();
        const geode::WireTopologyInspector inspector{ wire };
        const auto result = inspector.inspect_wire_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.nb_issues() == 0 && inspector.wire_topology_is_valid()
                && inspector.wire_is_connected(),
            "[valid topology] Wrong issues: ", result.string() );
    }

    void check_non_bijective_link_message()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        const auto& corner = wire.corner( builder.add_corner() );
        builder.corner_mesh_builder( corner )->create_point(
            geode::Point1D{ { 0 } } );
        builder.create_unique_vertices( 2 );
        builder.set_unique_vertex( { corner.component_id(), 0 }, 0 );
        // Corrupt the link: the corner vertex now points to unique vertex 1
        corner.mesh()
            .vertex_attribute_manager()
            .find_attribute< geode::VariableAttribute, geode::index_t >(
                wire.unique_vertex_attribute_id() )
            ->set_value( 0, 1 );
        const geode::WireTopologyInspector inspector{ wire };
        const auto result = inspector.inspect_wire_topology();
        const auto& non_bijective =
            result.unique_vertices_nonbijectively_linked_to_cmv;
        geode::OpenGeodeInspectorInspectionException::test(
            non_bijective.nb_issues() == 1
                && has_message( non_bijective, "linked to unique vertex 1" ),
            "[non bijective] Wrong issues: ", non_bijective.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            !inspector
                .wire_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex(),
            "[non bijective] The links should not be bijective." );
    }

    void check_line_end_without_corner()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        builder.create_unique_vertices( 2 );
        const std::array< geode::index_t, 2 > unique_vertices{ 0, 1 };
        const std::array< double, 2 > abscissas{ 0., 1. };
        const auto& line = wire_fixtures::add_line(
            wire, builder, unique_vertices, abscissas );
        builder.add_corner_line_boundary_relationship(
            wire_fixtures::add_corner( wire, builder, 0, 0. ), line );
        const geode::WireTopologyInspector inspector{ wire };
        const auto result = inspector.inspect_wire_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.lines.unique_vertices_linked_to_a_single_and_invalid_line
                    .nb_issues()
                == 1,
            "[line end] The free end of the Line should be reported: ",
            result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            !inspector.wire_topology_is_valid(),
            "[line end] The topology should not be valid." );
    }

    void check_corner_without_relationship()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        builder.create_unique_vertices( 2 );
        const std::array< geode::index_t, 2 > unique_vertices{ 0, 1 };
        const std::array< double, 2 > abscissas{ 0., 1. };
        const auto& line = wire_fixtures::add_line(
            wire, builder, unique_vertices, abscissas );
        builder.add_corner_line_boundary_relationship(
            wire_fixtures::add_corner( wire, builder, 0, 0. ), line );
        std::ignore = wire_fixtures::add_corner( wire, builder, 1, 1. );
        const geode::WireTopologyInspector inspector{ wire };
        const auto result = inspector.inspect_wire_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.corners
                    .unique_vertices_linked_to_not_internal_nor_boundary_corner
                    .nb_issues()
                == 1,
            "[corner without relationship] Wrong issues: ", result.string() );
    }

    void check_branching_topology()
    {
        const auto wire = wire_fixtures::branching_wire();
        const geode::WireTopologyInspector inspector{ wire };
        const auto result = inspector.inspect_wire_topology();
        const auto& lines = result.lines;
        geode::OpenGeodeInspectorInspectionException::test(
            has_message(
                lines.unique_vertices_linked_to_more_than_two_line_edges,
                "unique vertex 0 is shared by 3 Line edges" ),
            "[branching] Wrong messages: ", lines.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            result.corners.corners_incident_to_more_than_two_lines.nb_issues()
                == 1,
            "[branching] The branching Corner should be reported." );
    }

    void check_disconnected_topology()
    {
        const auto wire = wire_fixtures::disconnected_wire();
        const geode::WireTopologyInspector inspector{ wire };
        const auto result = inspector.inspect_wire_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.disconnected_chains.nb_issues() == 1
                && has_message( result.disconnected_chains, "2 chains" ),
            "[disconnected] Wrong issues: ", result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            result.nb_issues() == 1,
            "[disconnected] Only the chains should be reported: ",
            result.string() );
    }

    void check_unlinked_interior_vertex()
    {
        auto wire = wire_fixtures::valid_wire();
        geode::WireBuilder builder{ wire };
        const auto& line = *wire.lines().begin();
        // The vertex 1 is inside the first Line
        const geode::ComponentMeshVertex interior_vertex{ line.component_id(),
            1 };
        builder.unset_unique_vertex(
            interior_vertex, wire.unique_vertex( interior_vertex ) );
        const geode::WireTopologyInspector inspector{ wire };
        const auto result = inspector.inspect_wire_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.lines.lines_not_linked_to_a_unique_vertex.nb_issues() == 1
                && !inspector.line_vertices_are_associated_to_unique_vertices(
                    line )
                && !inspector.wire_topology_is_valid(),
            "[unlinked interior vertex] Wrong issues: ", result.string() );
    }

    void check_empty_wire()
    {
        const geode::Wire wire;
        const geode::WireTopologyInspector inspector{ wire };
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.inspect_wire_topology().nb_issues() == 0,
            "[empty wire] An empty Wire has no topology issue." );
    }
} // namespace

int main()
{
    try
    {
        geode::OpenGeodeInspectorInspectionLibrary::initialize();
        geode::Logger::set_level( geode::Logger::LEVEL::trace );
        check_valid_topology();
        check_non_bijective_link_message();
        check_line_end_without_corner();
        check_corner_without_relationship();
        check_branching_topology();
        check_disconnected_topology();
        check_unlinked_interior_vertex();
        check_empty_wire();

        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
