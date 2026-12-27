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
#include <tuple>

#include <absl/strings/match.h>

#include <geode/basic/assert.hpp>
#include <geode/basic/attribute_manager.hpp>
#include <geode/basic/logger.hpp>
#include <geode/basic/variable_attribute.hpp>

#include <geode/geometry/point.hpp>

#include <geode/mesh/builder/edged_curve_builder.hpp>
#include <geode/mesh/builder/point_set_builder.hpp>
#include <geode/mesh/builder/surface_mesh_builder.hpp>
#include <geode/mesh/core/point_set.hpp>
#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/builder/section_builder.hpp>
#include <geode/model/representation/core/section.hpp>

#include <geode/inspector/inspection/topology/section_topology.hpp>

namespace
{
    bool has_message( const geode::InspectionIssues< geode::index_t >& issues,
        std::string_view text )
    {
        return absl::StrContains( issues.string(), text );
    }

    void test_non_bijective_link_message()
    {
        geode::Section section;
        geode::SectionBuilder builder{ section };
        const auto& corner = section.corner( builder.add_corner() );
        builder.corner_mesh_builder( corner )->create_point(
            geode::Point2D{ { 0, 0 } } );
        builder.create_unique_vertices( 2 );
        builder.set_unique_vertex( { corner.component_id(), 0 }, 0 );
        // Corrupt the link: the corner vertex now points to unique vertex 1
        corner.mesh()
            .vertex_attribute_manager()
            .find_attribute< geode::VariableAttribute, geode::index_t >(
                section.unique_vertex_attribute_id() )
            ->set_value( 0, 1 );
        const geode::SectionTopologyInspector inspector{ section };
        const auto result = inspector.inspect_section_topology();
        const auto& non_bijective =
            result.unique_vertices_nonbijectively_linked_to_cmv;
        geode::OpenGeodeInspectorInspectionException::test(
            non_bijective.nb_issues() == 1,
            "[non bijective] Wrong number of non bijective issues" );
        geode::OpenGeodeInspectorInspectionException::test(
            !has_message( non_bijective, "inexistant" )
                && has_message( non_bijective, "linked to unique vertex 1" ),
            "[non bijective] Wrong message: ", non_bijective.string() );
    }

    void test_link_beyond_component_mesh()
    {
        geode::Section section;
        geode::SectionBuilder builder{ section };
        const std::array< geode::Point2D, 4 > points{
            geode::Point2D{ { 0, 0 } }, geode::Point2D{ { 1, 0 } },
            geode::Point2D{ { 0, 1 } }, geode::Point2D{ { 1, 1 } }
        };
        const auto& surface = section.surface( builder.add_surface() );
        auto surface_builder = builder.surface_mesh_builder( surface );
        builder.create_unique_vertices( 4 );
        for( const auto v : geode::LRange{ 4 } )
        {
            const auto& corner = section.corner( builder.add_corner() );
            builder.corner_mesh_builder( corner )->create_point( points[v] );
            builder.set_unique_vertex( { corner.component_id(), 0 }, v );
            surface_builder->create_point( points[v] );
            builder.set_unique_vertex( { surface.component_id(), v }, v );
        }
        surface_builder->create_polygon( { 0, 1, 2 } );
        surface_builder->create_polygon( { 1, 3, 2 } );
        surface_builder->compute_polygon_adjacencies();
        const auto& line = section.line( builder.add_line() );
        auto line_builder = builder.line_mesh_builder( line );
        line_builder->create_point( points[1] );
        line_builder->create_point( points[3] );
        line_builder->create_edge( 0, 1 );
        builder.set_unique_vertex( { line.component_id(), 0 }, 1 );
        builder.set_unique_vertex( { line.component_id(), 1 }, 3 );
        builder.add_line_surface_boundary_relationship( line, surface );
        std::ignore = surface_builder->delete_polygons( { false, true } );
        std::ignore = surface_builder->delete_isolated_vertices();
        const geode::SectionTopologyInspector inspector{ section };
        const auto result = inspector.inspect_section_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.unique_vertices_linked_to_inexistant_cmv.nb_issues() == 1,
            "[link beyond mesh] Link to deleted Surface vertex should be "
            "reported: ",
            result.string() );
    }

    bool reports_line_end_without_corner( const geode::Section& section )
    {
        const geode::SectionTopologyInspector inspector{ section };
        const auto result = inspector.inspect_section_topology();
        return has_message(
            result.lines.unique_vertices_linked_to_a_single_and_invalid_line,
            "is an end of Line" );
    }

    void test_internal_line_end_without_corner()
    {
        constexpr geode::index_t NB_BORDER_VERTICES{ 4 };
        constexpr geode::index_t LINE_START{ 0 };
        constexpr geode::index_t LINE_END{ 4 };
        const std::array< geode::Point2D, NB_BORDER_VERTICES + 1 > points{
            geode::Point2D{ { 0, 0 } }, geode::Point2D{ { 1, 0 } },
            geode::Point2D{ { 1, 1 } }, geode::Point2D{ { 0, 1 } },
            geode::Point2D{ { 0.5, 0.5 } }
        };
        geode::Section section;
        geode::SectionBuilder builder{ section };
        builder.create_unique_vertices( points.size() );
        const auto& surface = section.surface( builder.add_surface() );
        auto surface_builder = builder.surface_mesh_builder( surface );
        for( const auto vertex : geode::Indices{ points } )
        {
            surface_builder->create_point( points[vertex] );
            builder.set_unique_vertex(
                { surface.component_id(), vertex }, vertex );
        }
        for( const auto vertex : geode::Range{ NB_BORDER_VERTICES } )
        {
            surface_builder->create_polygon(
                { vertex, ( vertex + 1 ) % NB_BORDER_VERTICES, LINE_END } );
        }
        surface_builder->compute_polygon_adjacencies();
        const auto& line = section.line( builder.add_line() );
        auto line_builder = builder.line_mesh_builder( line );
        line_builder->create_point( points[LINE_START] );
        line_builder->create_point( points[LINE_END] );
        line_builder->create_edge( 0, 1 );
        builder.set_unique_vertex( { line.component_id(), 0 }, LINE_START );
        builder.set_unique_vertex( { line.component_id(), 1 }, LINE_END );
        builder.add_line_surface_internal_relationship( line, surface );
        const auto& start_corner = section.corner( builder.add_corner() );
        builder.corner_mesh_builder( start_corner )
            ->create_point( points[LINE_START] );
        builder.set_unique_vertex(
            { start_corner.component_id(), 0 }, LINE_START );
        builder.add_corner_line_boundary_relationship( start_corner, line );
        geode::OpenGeodeInspectorInspectionException::test(
            reports_line_end_without_corner( section ),
            "[line end without corner] The free end of the internal Line "
            "should be reported" );

        const auto& end_corner = section.corner( builder.add_corner() );
        builder.corner_mesh_builder( end_corner )
            ->create_point( points[LINE_END] );
        builder.set_unique_vertex( { end_corner.component_id(), 0 }, LINE_END );
        builder.add_corner_line_boundary_relationship( end_corner, line );
        builder.add_corner_surface_internal_relationship( end_corner, surface );
        geode::OpenGeodeInspectorInspectionException::test(
            !reports_line_end_without_corner( section ),
            "[line end without corner] A Line end on a Corner should not be "
            "reported" );
    }

    constexpr geode::index_t NB_TRIANGLE_VERTICES{ 3 };

    geode::Point2D triangle_point( geode::index_t unique_vertex )
    {
        const std::array< geode::Point2D, NB_TRIANGLE_VERTICES > points{
            geode::Point2D{ { 0, 0 } }, geode::Point2D{ { 1, 0 } },
            geode::Point2D{ { 0, 1 } }
        };
        return points[unique_vertex];
    }

    const geode::Line2D& create_line( const geode::Section& section,
        geode::SectionBuilder& builder,
        absl::Span< const geode::index_t > path )
    {
        const auto& line = section.line( builder.add_line() );
        auto line_builder = builder.line_mesh_builder( line );
        for( const auto vertex : geode::Indices{ path } )
        {
            line_builder->create_point( triangle_point( path[vertex] ) );
            builder.set_unique_vertex(
                { line.component_id(), vertex }, path[vertex] );
            if( vertex != 0 )
            {
                line_builder->create_edge( vertex - 1, vertex );
            }
        }
        return line;
    }

    void add_boundary_corner( const geode::Section& section,
        geode::SectionBuilder& builder,
        const geode::Line2D& line,
        geode::index_t unique_vertex )
    {
        const auto& corner = section.corner( builder.add_corner() );
        builder.corner_mesh_builder( corner )->create_point(
            triangle_point( unique_vertex ) );
        builder.set_unique_vertex(
            { corner.component_id(), 0 }, unique_vertex );
        builder.add_corner_line_boundary_relationship( corner, line );
    }

    geode::InspectionIssues< geode::index_t > corner_line_issues(
        const geode::Section& section )
    {
        const geode::SectionTopologyInspector inspector{ section };
        return inspector.inspect_section_topology()
            .corners.unique_vertices_linked_to_not_boundary_line_corner;
    }

    void test_lines_sharing_vertex_without_corner()
    {
        geode::Section section;
        geode::SectionBuilder builder{ section };
        builder.create_unique_vertices( NB_TRIANGLE_VERTICES );
        const auto& line0 = create_line( section, builder, { 0, 1 } );
        add_boundary_corner( section, builder, line0, 0 );
        const auto& line1 = create_line( section, builder, { 1, 2 } );
        add_boundary_corner( section, builder, line1, 2 );
        const geode::SectionTopologyInspector inspector{ section };
        const auto lines = inspector.inspect_lines_topology();
        const auto& without_corner =
            lines
                .unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner;
        const auto nb_free_line_vertices =
            lines
                .unique_vertices_linked_to_line_with_wrong_relationship_to_surface
                .nb_issues();
        geode::OpenGeodeInspectorInspectionException::test(
            without_corner.nb_issues() == 1
                && lines.nb_issues()
                       == without_corner.nb_issues() + nb_free_line_vertices,
            "[lines without corner] The vertex shared by the Lines should be "
            "counted in the ",
            lines.nb_issues(), " issues of the Lines: ", lines.string() );
    }

    void test_surface_without_mesh_keeps_topology_valid()
    {
        geode::Section section;
        geode::SectionBuilder builder{ section };
        builder.create_unique_vertices( NB_TRIANGLE_VERTICES );
        const auto& line = create_line( section, builder, { 0, 1, 2, 0 } );
        add_boundary_corner( section, builder, line, 0 );
        const auto& surface = section.surface( builder.add_surface() );
        builder.add_line_surface_boundary_relationship( line, surface );
        const geode::SectionTopologyInspector inspector{ section };
        const auto result = inspector.inspect_section_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.nb_issues() == 1
                && result.surfaces.surfaces_not_meshed.nb_issues() == 1,
            "[surface without mesh] Only the Surface without mesh should be "
            "reported: ",
            result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.section_topology_is_valid(),
            "[surface without mesh] The topology should be valid" );
    }

    void test_corner_line_vertices_count()
    {
        {
            geode::Section section;
            geode::SectionBuilder builder{ section };
            builder.create_unique_vertices( NB_TRIANGLE_VERTICES );
            const auto& line = create_line( section, builder, { 0, 1, 2 } );
            add_boundary_corner( section, builder, line, 0 );
            add_boundary_corner( section, builder, line, 2 );
            const auto issues = corner_line_issues( section );
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 0,
                "[corner line vertices] An open Line with one vertex on each "
                "boundary Corner should not be reported: ",
                issues.string() );
        }
        {
            geode::Section section;
            geode::SectionBuilder builder{ section };
            builder.create_unique_vertices( NB_TRIANGLE_VERTICES );
            const auto& line = create_line( section, builder, { 0, 1, 2, 0 } );
            add_boundary_corner( section, builder, line, 0 );
            const auto issues = corner_line_issues( section );
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 0,
                "[corner line vertices] A closed Line with both ends on its "
                "Corner should not be reported: ",
                issues.string() );
        }
        {
            geode::Section section;
            geode::SectionBuilder builder{ section };
            builder.create_unique_vertices( NB_TRIANGLE_VERTICES );
            const auto& line = create_line( section, builder, { 0, 1, 2 } );
            builder.line_mesh_builder( line )->create_edge( 2, 0 );
            add_boundary_corner( section, builder, line, 0 );
            const auto issues = corner_line_issues( section );
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 0,
                "[corner line vertices] A closed Line meshed as a loop should "
                "not be reported: ",
                issues.string() );
        }
        {
            geode::Section section;
            geode::SectionBuilder builder{ section };
            builder.create_unique_vertices( NB_TRIANGLE_VERTICES );
            const auto& line = create_line( section, builder, { 0, 1, 2, 0 } );
            add_boundary_corner( section, builder, line, 0 );
            add_boundary_corner( section, builder, line, 1 );
            const auto issues = corner_line_issues( section );
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 1
                    && has_message( issues,
                        "an open Line, so Line should have 1 cmv on this "
                        "unique vertex, but has 2" ),
                "[corner line vertices] An open Line with both ends on the "
                "same Corner should be reported: ",
                issues.string() );
        }
        {
            geode::Section section;
            geode::SectionBuilder builder{ section };
            builder.create_unique_vertices( NB_TRIANGLE_VERTICES );
            const auto& line = create_line( section, builder, { 0, 1 } );
            add_boundary_corner( section, builder, line, 0 );
            add_boundary_corner( section, builder, line, 1 );
            add_boundary_corner( section, builder, line, 2 );
            const auto issues = corner_line_issues( section );
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 1
                    && has_message( issues,
                        "an open Line, so Line should have 1 cmv on this "
                        "unique vertex, but has 0" ),
                "[corner line vertices] A Corner boundary of a Line that does "
                "not reach it should be reported: ",
                issues.string() );
        }
    }

    // A square Surface 0-1-2-3 of center 4, with two internal Lines 0-4 and 1-4
    // cutting it up to the center: its Corner is internal to the Surface and
    // boundary of both Lines
    void test_internal_corner_between_internal_lines()
    {
        constexpr geode::index_t CENTER{ 4 };
        const std::array points{ geode::Point2D{ { 0, 0 } },
            geode::Point2D{ { 1, 0 } }, geode::Point2D{ { 1, 1 } },
            geode::Point2D{ { 0, 1 } }, geode::Point2D{ { 0.5, 0.5 } } };
        geode::Section section;
        geode::SectionBuilder builder{ section };
        builder.create_unique_vertices( points.size() );
        const auto& surface = section.surface( builder.add_surface() );
        auto surface_builder = builder.surface_mesh_builder( surface );
        for( const auto vertex : geode::Indices{ points } )
        {
            surface_builder->create_point( points[vertex] );
            builder.set_unique_vertex(
                { surface.component_id(), vertex }, vertex );
        }
        for( const auto vertex : geode::Range{ CENTER } )
        {
            surface_builder->create_polygon(
                { vertex, ( vertex + 1 ) % CENTER, CENTER } );
        }
        surface_builder->compute_polygon_adjacencies();
        // Both sides of 1-4, then of 0-4
        for( const auto& edge :
            { geode::PolygonEdge{ 0, 1 }, geode::PolygonEdge{ 1, 2 },
                geode::PolygonEdge{ 0, 2 }, geode::PolygonEdge{ 3, 1 } } )
        {
            surface_builder->unset_polygon_adjacent( edge );
        }
        std::array< geode::uuid, 3 > corners;
        for( const auto c : geode::Indices{ corners } )
        {
            const auto vertex = c == 2 ? CENTER : c;
            corners[c] = builder.add_corner();
            const auto& corner = section.corner( corners[c] );
            builder.corner_mesh_builder( corner )->create_point(
                points[vertex] );
            builder.set_unique_vertex( { corner.component_id(), 0 }, vertex );
        }
        const auto add_line =
            [&]( absl::Span< const geode::index_t > path,
                geode::index_t first_corner,
                geode::index_t last_corner ) -> const geode::Line2D& {
            const auto& line = section.line( builder.add_line() );
            auto line_builder = builder.line_mesh_builder( line );
            for( const auto v : geode::Indices{ path } )
            {
                line_builder->create_point( points[path[v]] );
                builder.set_unique_vertex(
                    { line.component_id(), v }, path[v] );
                if( v != 0 )
                {
                    line_builder->create_edge( v - 1, v );
                }
            }
            for( const auto c : { first_corner, last_corner } )
            {
                builder.add_corner_line_boundary_relationship(
                    section.corner( corners[c] ), line );
            }
            return line;
        };
        builder.add_line_surface_boundary_relationship(
            add_line( { 0, 1 }, 0, 1 ), surface );
        builder.add_line_surface_boundary_relationship(
            add_line( { 1, 2, 3, 0 }, 1, 0 ), surface );
        builder.add_line_surface_internal_relationship(
            add_line( { 0, CENTER }, 0, 2 ), surface );
        builder.add_line_surface_internal_relationship(
            add_line( { 1, CENTER }, 1, 2 ), surface );
        builder.add_corner_surface_internal_relationship(
            section.corner( corners[2] ), surface );

        const geode::SectionTopologyInspector inspector{ section };
        const auto result = inspector.inspect_section_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.nb_issues() == 0,
            "[internal corner] A Corner internal to a Surface and boundary of "
            "several Lines should not be reported: ",
            result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.section_topology_is_valid(),
            "[internal corner] A Section without topology issue should have a "
            "valid topology" );
    }

    void test_free_corner()
    {
        geode::Section section;
        geode::SectionBuilder builder{ section };
        builder.create_unique_vertices( 1 );
        const auto& corner = section.corner( builder.add_corner() );
        builder.corner_mesh_builder( corner )->create_point(
            triangle_point( 0 ) );
        builder.set_unique_vertex( { corner.component_id(), 0 }, 0 );
        const geode::SectionCornersTopology inspector{ section };
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.corner_is_not_internal_nor_boundary( 0 ).has_value()
                && !inspector.section_corner_topology_is_valid( 0 ),
            "[free corner] A Corner neither internal nor boundary should be "
            "reported and not valid" );
    }
} // namespace

int main()
{
    try
    {
        geode::OpenGeodeInspectorInspectionLibrary::initialize();
        test_non_bijective_link_message();
        test_link_beyond_component_mesh();
        test_internal_line_end_without_corner();
        test_corner_line_vertices_count();
        test_lines_sharing_vertex_without_corner();
        test_surface_without_mesh_keeps_topology_valid();
        test_internal_corner_between_internal_lines();
        test_free_corner();
        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
