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

#include <array>
#include <optional>
#include <tuple>
#include <vector>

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
    template < typename Index >
    bool has_message(
        const geode::InspectionIssues< Index >& issues, std::string_view text )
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
                && inspector.wire_is_connected() && inspector.wire_is_open(),
            "[valid topology] Wrong issues: ", result.string() );
    }

    void check_components_without_mesh()
    {
        auto wire = wire_fixtures::valid_wire();
        geode::WireBuilder builder{ wire };
        const geode::WireTopologyInspector inspector{ wire };
        std::ignore = builder.add_corner();
        const auto corner_result = inspector.inspect_wire_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            corner_result.nb_issues() == 1
                && corner_result.corners.corners_not_meshed.nb_issues() == 1
                && inspector.wire_topology_is_valid(),
            "[components without mesh] A Corner without mesh should be "
            "reported in a valid Wire: ",
            corner_result.string() );
        std::ignore = builder.add_line();
        const auto line_result = inspector.inspect_wire_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            line_result.lines.lines_not_meshed.nb_issues() == 1
                && !inspector.wire_is_connected()
                && !inspector.wire_topology_is_valid(),
            "[components without mesh] A Line without mesh should not be "
            "connected to the other Lines: ",
            line_result.string() );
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

    geode::uuid branching_corner_id( const geode::Wire& wire )
    {
        std::optional< geode::uuid > corner_id;
        for( const auto& corner : wire.corners() )
        {
            if( wire.nb_incidences( corner.id() ) == 3 )
            {
                geode::OpenGeodeInspectorInspectionException::test(
                    !corner_id, "Only one Corner has three Lines" );
                corner_id = corner.id();
            }
        }
        geode::OpenGeodeInspectorInspectionException::test(
            corner_id.has_value(), "A Corner has three Lines" );
        return corner_id.value();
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
        const auto& corner_issues =
            result.corners.corners_incident_to_more_than_two_lines;
        geode::OpenGeodeInspectorInspectionException::test(
            corner_issues.nb_issues() == 1
                && corner_issues.issues()[0] == branching_corner_id( wire ),
            "[branching] The branching Corner should be reported." );
    }

    void check_disconnected_topology()
    {
        const auto wire = wire_fixtures::disconnected_wire();
        const geode::WireTopologyInspector inspector{ wire };
        const auto result = inspector.inspect_wire_topology();
        std::vector< geode::uuid > line_ids;
        for( const auto& line : wire.active_lines() )
        {
            line_ids.push_back( line.id() );
        }
        const auto& chains = result.disconnected_chains;
        geode::OpenGeodeInspectorInspectionException::test(
            line_ids.size() == 2 && chains.nb_issues() == 1
                && chains.issues()[0] == line_ids[1],
            "[disconnected] The Line of the second chain should be reported "
            "by its uuid: ",
            result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            has_message( chains, "is in chain 1 of the 2 chains" )
                && has_message( chains, line_ids[1].string() )
                && !has_message( chains, line_ids[0].string() ),
            "[disconnected] The message should name the chain of the Line: ",
            result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            result.nb_issues() == 1,
            "[disconnected] Only the chains should be reported: ",
            result.string() );
    }

    // A chain of three Lines whose middle Corner (unique vertex 1) is also
    // declared a boundary of the last Line, which has an isolated vertex on
    // the Corner: the Line edges form a valid chain, but the Corner is
    // incident to three Lines.
    void check_corner_incident_to_three_lines()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        constexpr geode::index_t NB_LINES{ 3 };
        builder.create_unique_vertices( NB_LINES + 1 );
        std::vector< geode::uuid > corner_ids;
        for( const auto vertex : geode::Range{ NB_LINES + 1 } )
        {
            corner_ids.push_back( wire_fixtures::add_corner(
                wire, builder, vertex, static_cast< double >( vertex ) )
                    .id() );
        }
        std::vector< geode::uuid > line_ids;
        for( const auto line : geode::Range{ NB_LINES } )
        {
            const std::array< geode::index_t, 2 > unique_vertices{ line,
                line + 1 };
            const std::array< double, 2 > abscissas{
                static_cast< double >( line ), static_cast< double >( line + 1 )
            };
            const auto& line_component = wire_fixtures::add_line(
                wire, builder, unique_vertices, abscissas );
            line_ids.push_back( line_component.id() );
            builder.add_corner_line_boundary_relationship(
                wire.corner( corner_ids[line] ), line_component );
            builder.add_corner_line_boundary_relationship(
                wire.corner( corner_ids[line + 1] ), line_component );
        }
        const auto& last_line = wire.line( line_ids[2] );
        const auto isolated_vertex =
            builder.line_mesh_builder( last_line )
                ->create_point( geode::Point1D{ { 1. } } );
        builder.set_unique_vertex(
            { last_line.component_id(), isolated_vertex }, 1 );
        builder.add_corner_line_boundary_relationship(
            wire.corner( corner_ids[1] ), last_line );

        const geode::WireTopologyInspector inspector{ wire };
        const auto result = inspector.inspect_wire_topology();
        const auto& corner_issues =
            result.corners.corners_incident_to_more_than_two_lines;
        geode::OpenGeodeInspectorInspectionException::test(
            corner_issues.nb_issues() == 1
                && corner_issues.issues()[0] == corner_ids[1]
                && result.nb_issues() == 1,
            "[three lines] Only the Corner incident to three Lines should be "
            "reported: ",
            result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            !inspector.wire_topology_is_valid(),
            "[three lines] The topology validity should agree with the "
            "inspection." );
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

    void check_valid_topology_of(
        std::string_view label, const geode::Wire& wire )
    {
        const geode::WireTopologyInspector inspector{ wire };
        const auto result = inspector.inspect_wire_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.nb_issues() == 0 && inspector.wire_topology_is_valid(), "[",
            label, "] Wrong issues: ", result.string() );
    }

    void check_single_line_and_loops()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        wire_fixtures::add_single_line_chain( wire, builder );
        check_valid_topology_of( "single line", wire );
        const geode::WireTopologyInspector inspector{ wire };
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.wire_is_open(), "[single line] The Wire is open." );
    }

    void check_closed_wire( std::string_view label, const geode::Wire& wire )
    {
        const geode::WireTopologyInspector inspector{ wire };
        const auto result = inspector.inspect_wire_topology();
        const auto& issues = result.closed_chains;
        geode::OpenGeodeInspectorInspectionException::test(
            issues.nb_issues() == 1 && result.nb_issues() == 1
                && has_message( issues, "a Wire must be open" )
                && has_message( issues, issues.issues()[0].string() )
                && !inspector.wire_is_open()
                && !inspector.wire_topology_is_valid(),
            "[", label,
            "] The closed chain should be reported: ", result.string() );
    }

    void check_closed_loops()
    {
        check_closed_wire( "closed loop, one vertex",
            wire_fixtures::closed_loop_wire_one_vertex() );
        check_closed_wire( "closed loop, two vertices",
            wire_fixtures::closed_loop_wire_two_vertices() );
        check_closed_wire( "closed loop, two Lines",
            wire_fixtures::closed_loop_wire_two_lines() );
    }

    void check_embedded_corner()
    {
        // A Corner on a Line must be one of its boundaries
        const auto wire = wire_fixtures::embedded_corner_wire();
        const geode::WireTopologyInspector inspector{ wire };
        const auto result = inspector.inspect_wire_topology();
        const auto& issues =
            result.corners.unique_vertices_linked_to_not_boundary_line_corner;
        geode::OpenGeodeInspectorInspectionException::test(
            issues.nb_issues() == 1 && issues.issues()[0] == 1
                && has_message( issues, "but is not a boundary of the Line" )
                && !inspector.wire_topology_is_valid(),
            "[embedded corner] The embedded Corner should be reported: ",
            result.string() );
        for( const auto& corner : wire.corners() )
        {
            if( wire.nb_embeddings( corner.id() ) == 1 )
            {
                geode::OpenGeodeInspectorInspectionException::test(
                    has_message( issues, corner.id().string() ),
                    "[embedded corner] The Corner uuid should be in the "
                    "message: ",
                    issues.string() );
            }
        }
    }

    void check_empty_wire()
    {
        const geode::Wire wire;
        const geode::WireTopologyInspector inspector{ wire };
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.inspect_wire_topology().nb_issues() == 0,
            "[empty wire] An empty Wire has no topology issue." );
        // As for Section: no unique vertex is not a valid topology, whereas
        // the inspection finds no issue
        geode::OpenGeodeInspectorInspectionException::test(
            !inspector.wire_topology_is_valid() && inspector.wire_is_connected()
                && inspector.wire_is_open(),
            "[empty wire] Wrong validity of an empty Wire." );
    }
} // namespace

int main()
{
    try
    {
        geode::OpenGeodeInspectorInspectionLibrary::initialize();
        geode::Logger::set_level( geode::Logger::LEVEL::trace );
        check_valid_topology();
        check_components_without_mesh();
        check_non_bijective_link_message();
        check_line_end_without_corner();
        check_corner_without_relationship();
        check_branching_topology();
        check_disconnected_topology();
        check_corner_incident_to_three_lines();
        check_unlinked_interior_vertex();
        check_single_line_and_loops();
        check_closed_loops();
        check_embedded_corner();
        check_empty_wire();

        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
