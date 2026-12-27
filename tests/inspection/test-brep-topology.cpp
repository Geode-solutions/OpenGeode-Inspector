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
#include <functional>
#include <tuple>

#include <absl/algorithm/container.h>
#include <absl/container/flat_hash_map.h>
#include <absl/strings/match.h>

#include <geode/basic/assert.hpp>
#include <geode/basic/attribute_manager.hpp>
#include <geode/basic/logger.hpp>
#include <geode/basic/variable_attribute.hpp>

#include <geode/geometry/point.hpp>

#include <geode/mesh/builder/edged_curve_builder.hpp>
#include <geode/mesh/builder/point_set_builder.hpp>
#include <geode/mesh/builder/solid_mesh_builder.hpp>
#include <geode/mesh/builder/surface_mesh_builder.hpp>
#include <geode/mesh/core/edged_curve.hpp>
#include <geode/mesh/core/point_set.hpp>
#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/mixin/core/block.hpp>
#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/mixin/core/model_boundary.hpp>
#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/builder/brep_builder.hpp>
#include <geode/model/representation/core/brep.hpp>

#include <geode/inspector/inspection/topology/brep_topology.hpp>

namespace
{
    class CorruptingBRepBuilder : public geode::BRepBuilder
    {
    public:
        using geode::BRepBuilder::BRepBuilder;
        using geode::CornersBuilder3D::delete_corner;
    };

    bool has_message( const geode::InspectionIssues< geode::index_t >& issues,
        std::string_view text )
    {
        return absl::StrContains( issues.string(), text );
    }

    void test_non_bijective_link_message()
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        const auto& corner = brep.corner( builder.add_corner() );
        builder.corner_mesh_builder( corner )->create_point(
            geode::Point3D{ { 0, 0, 0 } } );
        builder.create_unique_vertices( 2 );
        builder.set_unique_vertex( { corner.component_id(), 0 }, 0 );
        // Corrupt the link: the corner vertex now points to unique vertex 1
        corner.mesh()
            .vertex_attribute_manager()
            .find_attribute< geode::VariableAttribute, geode::index_t >(
                brep.unique_vertex_attribute_id() )
            ->set_value( 0, 1 );
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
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

    void test_line_embedded_in_block_message()
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        const auto& block = brep.block( builder.add_block() );
        auto block_builder = builder.block_mesh_builder( block );
        block_builder->create_point( geode::Point3D{ { 0, 0, 0 } } );
        block_builder->create_point( geode::Point3D{ { 4, 0, 0 } } );
        block_builder->create_point( geode::Point3D{ { 0, 4, 0 } } );
        block_builder->create_point( geode::Point3D{ { 0, 0, 4 } } );
        block_builder->create_polyhedron( { 0, 1, 2, 3 },
            { { 1, 3, 2 }, { 0, 2, 3 }, { 3, 1, 0 }, { 0, 1, 2 } } );
        const auto& line = brep.line( builder.add_line() );
        auto line_builder = builder.line_mesh_builder( line );
        line_builder->create_point( geode::Point3D{ { 1, 1, 1 } } );
        line_builder->create_point( geode::Point3D{ { 1, 1, 2 } } );
        line_builder->create_edge( 0, 1 );
        builder.add_line_block_internal_relationship( line, block );
        builder.create_unique_vertices( 6 );
        for( const auto v : geode::LRange{ 4 } )
        {
            builder.set_unique_vertex( { block.component_id(), v }, v );
        }
        // The line vertices are not linked to block mesh vertices
        builder.set_unique_vertex( { line.component_id(), 0 }, 4 );
        builder.set_unique_vertex( { line.component_id(), 1 }, 5 );
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        const auto& issues =
            result.lines
                .unique_vertices_linked_to_a_line_with_invalid_embeddings;
        geode::OpenGeodeInspectorInspectionException::test(
            issues.nb_issues() == 2,
            "[line in block] Wrong number of invalid embedding issues: ",
            issues.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            has_message( issues, "which is embedded in Block" )
                && has_message(
                    issues, "not linked to the Block mesh vertices" ),
            "[line in block] Wrong message: ", issues.string() );
    }

    void test_free_line_message()
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        const auto& line = brep.line( builder.add_line() );
        auto line_builder = builder.line_mesh_builder( line );
        line_builder->create_point( geode::Point3D{ { 0, 0, 0 } } );
        line_builder->create_point( geode::Point3D{ { 1, 0, 0 } } );
        line_builder->create_point( geode::Point3D{ { 2, 0, 0 } } );
        line_builder->create_edge( 0, 1 );
        line_builder->create_edge( 1, 2 );
        builder.create_unique_vertices( 3 );
        for( const auto vertex : geode::LRange{ 3 } )
        {
            builder.set_unique_vertex(
                { line.component_id(), vertex }, vertex );
        }
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        const auto& issues = result.lines.lines_not_embedded_nor_incident;
        geode::OpenGeodeInspectorInspectionException::test(
            issues.nb_issues() == 1,
            "[free line] Wrong number of not embedded nor incident issues: ",
            issues.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            issues.issues().front() == line.id(),
            "[free line] Wrong reported Line: ", issues.string() );
    }

    void test_multiply_embedded_line()
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        const auto& block0 = brep.block( builder.add_block() );
        const auto& block1 = brep.block( builder.add_block() );
        const auto& surface = brep.surface( builder.add_surface() );
        const auto& line_in_blocks = brep.line( builder.add_line() );
        const auto& line_in_block_and_surface = brep.line( builder.add_line() );
        const auto& line_in_block = brep.line( builder.add_line() );
        builder.add_line_block_internal_relationship( line_in_blocks, block0 );
        builder.add_line_block_internal_relationship( line_in_blocks, block1 );
        builder.add_line_block_internal_relationship(
            line_in_block_and_surface, block0 );
        builder.add_line_surface_internal_relationship(
            line_in_block_and_surface, surface );
        builder.add_line_block_internal_relationship( line_in_block, block1 );
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        const auto& issues = result.lines.lines_multiply_embedded;
        geode::OpenGeodeInspectorInspectionException::test(
            issues.nb_issues() == 2,
            "[multiply embedded line] Wrong number of issues: ",
            issues.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            absl::c_find( issues.issues(), line_in_blocks.id() )
                    != issues.issues().end()
                && absl::c_find(
                       issues.issues(), line_in_block_and_surface.id() )
                       != issues.issues().end(),
            "[multiply embedded line] Wrong reported Lines: ",
            issues.string() );
    }

    void test_multiply_embedded_surface()
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        const auto& block0 = brep.block( builder.add_block() );
        const auto& block1 = brep.block( builder.add_block() );
        const auto& surface_in_blocks = brep.surface( builder.add_surface() );
        const auto& surface_in_block = brep.surface( builder.add_surface() );
        builder.add_surface_block_internal_relationship(
            surface_in_blocks, block0 );
        builder.add_surface_block_internal_relationship(
            surface_in_blocks, block1 );
        builder.add_surface_block_internal_relationship(
            surface_in_block, block0 );
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        const auto& issues = result.surfaces.surfaces_multiply_embedded;
        geode::OpenGeodeInspectorInspectionException::test(
            issues.nb_issues() == 1,
            "[multiply embedded surface] Wrong number of issues: ",
            issues.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            issues.issues().front() == surface_in_blocks.id(),
            "[multiply embedded surface] Wrong reported Surface: ",
            issues.string() );
    }

    void test_checks_independent_of_failing_check()
    {
        geode::BRep brep;
        CorruptingBRepBuilder builder{ brep };
        builder.create_unique_vertices( 1 );
        std::vector< geode::uuid > corner_ids;
        for( const auto c : geode::LRange{ 3 } )
        {
            const auto& corner = brep.corner( builder.add_corner() );
            builder.corner_mesh_builder( corner )->create_point(
                geode::Point3D{ { static_cast< double >( c ), 0, 0 } } );
            builder.set_unique_vertex( { corner.component_id(), 0 }, 0 );
            corner_ids.push_back( corner.id() );
        }
        // The unique vertex keeps a link to the deleted corner: checks
        // reaching this link throw
        builder.delete_corner( brep.corner( corner_ids[2] ) );
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.unique_vertices_linked_to_inexistant_cmv.nb_issues() == 1,
            "[failing check] Link to deleted corner should be reported" );
        geode::OpenGeodeInspectorInspectionException::test(
            result.corners.unique_vertices_linked_to_multiple_corners
                    .nb_issues()
                == 1,
            "[failing check] Multiple corners should be reported" );
        // The multiply embedded check throws on the deleted corner, the
        // following check must still be run
        geode::OpenGeodeInspectorInspectionException::test(
            result.corners
                    .unique_vertices_linked_to_not_internal_nor_boundary_corner
                    .nb_issues()
                == 1,
            "[failing check] Corner neither internal nor boundary should be "
            "reported" );
    }

    void test_empty_model_boundary()
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        std::ignore = builder.add_model_boundary();
        const auto& corner = brep.corner( builder.add_corner() );
        builder.corner_mesh_builder( corner )->create_point(
            geode::Point3D{ { 0, 0, 0 } } );
        builder.create_unique_vertices( 1 );
        builder.set_unique_vertex( { corner.component_id(), 0 }, 0 );
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.blocks.model_boundaries_dont_form_a_closed_surface
                    .nb_issues()
                == 0,
            "[empty model boundary] Empty model boundary should not be "
            "reported" );
    }

    class TwoCubesBuilder
    {
    public:
        explicit TwoCubesBuilder( geode::BRep& brep )
            : brep_( brep ), builder_( brep )
        {
            for( const auto z_value : { 0., 1. } )
            {
                for( const auto y_value : { 0., 1. } )
                {
                    for( const auto x_value : { 0., 1., 2. } )
                    {
                        std::ignore = corner(
                            geode::Point3D{ { x_value, y_value, z_value } } );
                    }
                }
            }
        }

        geode::index_t corner( const geode::Point3D& point )
        {
            const auto& corner = brep_.corner( builder_.add_corner() );
            builder_.corner_mesh_builder( corner )->create_point( point );
            const auto unique_vertex = builder_.create_unique_vertex();
            builder_.set_unique_vertex(
                { corner.component_id(), 0 }, unique_vertex );
            corners_.push_back( corner.id() );
            points_.push_back( point );
            return unique_vertex;
        }

        geode::index_t vertex( geode::index_t x_index,
            geode::index_t y_index,
            geode::index_t z_index ) const
        {
            return x_index + 3 * y_index + 6 * z_index;
        }

        const geode::Line3D& line(
            geode::index_t vertex0, geode::index_t vertex1 )
        {
            const auto [first, second] = std::minmax( vertex0, vertex1 );
            if( const auto it = lines_.find( { first, second } );
                it != lines_.end() )
            {
                return brep_.line( it->second );
            }
            const auto& line = brep_.line( builder_.add_line() );
            auto mesh_builder = builder_.line_mesh_builder( line );
            for( const auto unique_vertex : { first, second } )
            {
                const auto line_vertex =
                    mesh_builder->create_point( points_[unique_vertex] );
                builder_.set_unique_vertex(
                    { line.component_id(), line_vertex }, unique_vertex );
                builder_.add_corner_line_boundary_relationship(
                    brep_.corner( corners_[unique_vertex] ), line );
            }
            mesh_builder->create_edge( 0, 1 );
            lines_.emplace( std::make_pair( first, second ), line.id() );
            return line;
        }

        const geode::Surface3D& surface(
            absl::Span< const geode::index_t > polygon )
        {
            const auto& surface = brep_.surface( builder_.add_surface() );
            auto mesh_builder = builder_.surface_mesh_builder( surface );
            for( const auto local_vertex : geode::Indices{ polygon } )
            {
                mesh_builder->create_point( points_[polygon[local_vertex]] );
                builder_.set_unique_vertex(
                    { surface.component_id(), local_vertex },
                    polygon[local_vertex] );
                builder_.add_line_surface_boundary_relationship(
                    line( polygon[local_vertex],
                        polygon[( local_vertex + 1 ) % polygon.size()] ),
                    surface );
            }
            for( const auto local_vertex :
                geode::Range{ 1, polygon.size() - 1 } )
            {
                mesh_builder->create_polygon(
                    { 0, local_vertex, local_vertex + 1 } );
            }
            mesh_builder->compute_polygon_adjacencies();
            return surface;
        }

        const geode::Surface3D& surface_without_lines(
            absl::Span< const geode::Point3D > points,
            absl::Span< const std::array< geode::index_t, 3 > > triangles )
        {
            const auto& surface = brep_.surface( builder_.add_surface() );
            auto mesh_builder = builder_.surface_mesh_builder( surface );
            for( const auto& point : points )
            {
                const auto vertex = mesh_builder->create_point( point );
                builder_.set_unique_vertex( { surface.component_id(), vertex },
                    builder_.create_unique_vertex() );
            }
            for( const auto& triangle : triangles )
            {
                mesh_builder->create_polygon( triangle );
            }
            mesh_builder->compute_polygon_adjacencies();
            return surface;
        }

        std::vector< geode::uuid > outer_surfaces()
        {
            std::vector< geode::uuid > surfaces;
            for( const geode::index_t min_x : { 0, 1 } )
            {
                const auto max_x = min_x + 1;
                for( const auto& polygon :
                    { std::array{ vertex( min_x, 0, 0 ), vertex( min_x, 1, 0 ),
                          vertex( max_x, 1, 0 ), vertex( max_x, 0, 0 ) },
                        std::array{ vertex( min_x, 0, 1 ),
                            vertex( max_x, 0, 1 ), vertex( max_x, 1, 1 ),
                            vertex( min_x, 1, 1 ) },
                        std::array{ vertex( min_x, 0, 0 ),
                            vertex( max_x, 0, 0 ), vertex( max_x, 0, 1 ),
                            vertex( min_x, 0, 1 ) },
                        std::array{ vertex( min_x, 1, 0 ),
                            vertex( min_x, 1, 1 ), vertex( max_x, 1, 1 ),
                            vertex( max_x, 1, 0 ) } } )
                {
                    surfaces.push_back( surface( polygon ).id() );
                }
            }
            for( const geode::index_t side_x : { 0, 2 } )
            {
                surfaces.push_back( surface(
                    std::array{ vertex( side_x, 0, 0 ), vertex( side_x, 0, 1 ),
                        vertex( side_x, 1, 1 ), vertex( side_x, 1, 0 ) } )
                        .id() );
            }
            return surfaces;
        }

        const geode::Block3D& merged_block(
            absl::Span< const geode::uuid > internal_surfaces )
        {
            const auto& block = brep_.block( builder_.add_block() );
            for( const auto& surface_id : outer_surfaces() )
            {
                builder_.add_surface_block_boundary_relationship(
                    brep_.surface( surface_id ), block );
            }
            for( const auto& surface_id : internal_surfaces )
            {
                builder_.add_surface_block_internal_relationship(
                    brep_.surface( surface_id ), block );
            }
            return block;
        }

    private:
        geode::BRep& brep_;
        geode::BRepBuilder builder_;
        std::vector< geode::uuid > corners_;
        std::vector< geode::Point3D > points_;
        absl::flat_hash_map< std::pair< geode::index_t, geode::index_t >,
            geode::uuid >
            lines_;
    };

    geode::index_t nb_split_blocks( const geode::BRep& brep )
    {
        const geode::BRepTopologyInspector inspector{ brep };
        return inspector.inspect_brep_topology()
            .blocks.blocks_split_by_internal_surfaces.nb_issues();
    }

    void test_block_split_by_internal_surface_without_lines()
    {
        geode::BRep open_surface;
        {
            TwoCubesBuilder cubes{ open_surface };
            const auto& fault = cubes.surface_without_lines(
                std::array{ geode::Point3D{ { 0.5, 0.2, 0.2 } },
                    geode::Point3D{ { 0.5, 0.8, 0.2 } },
                    geode::Point3D{ { 0.5, 0.5, 0.8 } } },
                std::array< std::array< geode::index_t, 3 >, 1 >{
                    { { 0, 1, 2 } } } );
            std::ignore = cubes.merged_block( std::array{ fault.id() } );
        }
        geode::OpenGeodeInspectorInspectionException::test(
            nb_split_blocks( open_surface ) == 0,
            "[split block] Internal Surface without Lines but with a free "
            "border should not be reported" );

        geode::BRep closed_surface;
        {
            TwoCubesBuilder cubes{ closed_surface };
            const auto& lens = cubes.surface_without_lines(
                std::array{ geode::Point3D{ { 0.2, 0.2, 0.2 } },
                    geode::Point3D{ { 0.8, 0.2, 0.2 } },
                    geode::Point3D{ { 0.2, 0.8, 0.2 } },
                    geode::Point3D{ { 0.2, 0.2, 0.8 } } },
                std::array{ std::array< geode::index_t, 3 >{ 1, 3, 2 },
                    std::array< geode::index_t, 3 >{ 0, 2, 3 },
                    std::array< geode::index_t, 3 >{ 3, 1, 0 },
                    std::array< geode::index_t, 3 >{ 0, 1, 2 } } );
            std::ignore = cubes.merged_block( std::array{ lens.id() } );
        }
        geode::OpenGeodeInspectorInspectionException::test(
            nb_split_blocks( closed_surface ) == 1,
            "[split block] Closed internal Surface without Lines should be "
            "reported" );
    }

    void test_block_split_by_internal_surface()
    {
        geode::BRep separated;
        {
            TwoCubesBuilder cubes{ separated };
            geode::BRepBuilder builder{ separated };
            const auto outer = cubes.outer_surfaces();
            const auto& fault = cubes.surface(
                std::array{ cubes.vertex( 1, 0, 0 ), cubes.vertex( 1, 0, 1 ),
                    cubes.vertex( 1, 1, 1 ), cubes.vertex( 1, 1, 0 ) } );
            for( const auto side : { 0, 1 } )
            {
                const auto& block = separated.block( builder.add_block() );
                for( const auto face : geode::Range{ 4 } )
                {
                    builder.add_surface_block_boundary_relationship(
                        separated.surface( outer[4 * side + face] ), block );
                }
                builder.add_surface_block_boundary_relationship(
                    separated.surface( outer[8 + side] ), block );
                builder.add_surface_block_boundary_relationship( fault, block );
            }
        }
        geode::OpenGeodeInspectorInspectionException::test(
            nb_split_blocks( separated ) == 0,
            "[split block] Two Blocks separated by a Surface should not be "
            "reported" );

        geode::BRep merged;
        {
            TwoCubesBuilder cubes{ merged };
            const auto& fault = cubes.surface(
                std::array{ cubes.vertex( 1, 0, 0 ), cubes.vertex( 1, 0, 1 ),
                    cubes.vertex( 1, 1, 1 ), cubes.vertex( 1, 1, 0 ) } );
            std::ignore = cubes.merged_block( std::array{ fault.id() } );
        }
        geode::OpenGeodeInspectorInspectionException::test(
            nb_split_blocks( merged ) == 1,
            "[split block] Block split by an internal Surface should be "
            "reported" );

        geode::BRep merged_two_surfaces;
        {
            TwoCubesBuilder cubes{ merged_two_surfaces };
            const auto& lower =
                cubes.surface( std::array{ cubes.vertex( 1, 0, 0 ),
                    cubes.vertex( 1, 1, 1 ), cubes.vertex( 1, 1, 0 ) } );
            const auto& upper =
                cubes.surface( std::array{ cubes.vertex( 1, 0, 0 ),
                    cubes.vertex( 1, 0, 1 ), cubes.vertex( 1, 1, 1 ) } );
            std::ignore =
                cubes.merged_block( std::array{ lower.id(), upper.id() } );
        }
        geode::OpenGeodeInspectorInspectionException::test(
            nb_split_blocks( merged_two_surfaces ) == 1,
            "[split block] Block split by two internal Surfaces sharing a "
            "Line should be reported" );

        geode::BRep fault_tip;
        {
            TwoCubesBuilder cubes{ fault_tip };
            const auto tip = cubes.corner( geode::Point3D{ { 1, 0.5, 0.5 } } );
            const auto& fault = cubes.surface( std::array{
                cubes.vertex( 1, 0, 0 ), tip, cubes.vertex( 1, 1, 0 ) } );
            std::ignore = cubes.merged_block( std::array{ fault.id() } );
        }
        geode::OpenGeodeInspectorInspectionException::test(
            nb_split_blocks( fault_tip ) == 0,
            "[split block] Internal Surface ending inside the Block should "
            "not be reported" );

        geode::BRep closed;
        {
            TwoCubesBuilder cubes{ closed };
            const std::array tetrahedron{ cubes.corner( geode::Point3D{
                                              { 0.2, 0.2, 0.2 } } ),
                cubes.corner( geode::Point3D{ { 0.8, 0.2, 0.2 } } ),
                cubes.corner( geode::Point3D{ { 0.2, 0.8, 0.2 } } ),
                cubes.corner( geode::Point3D{ { 0.2, 0.2, 0.8 } } ) };
            std::vector< geode::uuid > sides;
            for( const auto& facet :
                { std::array{ 1, 3, 2 }, std::array{ 0, 2, 3 },
                    std::array{ 3, 1, 0 }, std::array{ 0, 1, 2 } } )
            {
                sides.push_back( cubes
                        .surface( std::array{ tetrahedron[facet[0]],
                            tetrahedron[facet[1]], tetrahedron[facet[2]] } )
                        .id() );
            }
            const auto& fault = cubes.surface(
                std::array{ cubes.vertex( 1, 0, 0 ), cubes.vertex( 1, 0, 1 ),
                    cubes.vertex( 1, 1, 1 ), cubes.vertex( 1, 1, 0 ) } );
            geode::BRepBuilder builder{ closed };
            const auto& block = closed.block( builder.add_block() );
            const auto outer = cubes.outer_surfaces();
            for( const auto face : geode::Range{ 4 } )
            {
                builder.add_surface_block_boundary_relationship(
                    closed.surface( outer[face] ), block );
            }
            builder.add_surface_block_boundary_relationship(
                closed.surface( outer[8] ), block );
            builder.add_surface_block_boundary_relationship( fault, block );
            for( const auto& side : sides )
            {
                builder.add_surface_block_internal_relationship(
                    closed.surface( side ), block );
            }
        }
        geode::OpenGeodeInspectorInspectionException::test(
            nb_split_blocks( closed ) == 1,
            "[split block] Block containing a closed internal Surface "
            "should be reported" );
    }

    void add_block( const geode::BRep& brep,
        geode::BRepBuilder& builder,
        absl::Span< const geode::uuid > boundary_surfaces )
    {
        const auto& block = brep.block( builder.add_block() );
        for( const auto& surface_id : boundary_surfaces )
        {
            builder.add_surface_block_boundary_relationship(
                brep.surface( surface_id ), block );
        }
    }

    void add_model_boundary( const geode::BRep& brep,
        geode::BRepBuilder& builder,
        absl::Span< const geode::uuid > items )
    {
        const auto& boundary =
            brep.model_boundary( builder.add_model_boundary() );
        for( const auto& surface_id : items )
        {
            builder.add_surface_in_model_boundary(
                brep.surface( surface_id ), boundary );
        }
    }

    std::vector< geode::uuid > boundary_lines(
        const geode::BRep& brep, const geode::uuid& surface_id )
    {
        std::vector< geode::uuid > lines;
        for( const auto& line : brep.boundaries( brep.surface( surface_id ) ) )
        {
            lines.push_back( line.id() );
        }
        return lines;
    }

    std::vector< geode::uuid > all_but_first(
        absl::Span< const geode::uuid > surfaces )
    {
        return { surfaces.begin() + 1, surfaces.end() };
    }

    bool names_exactly_lines( const geode::BRep& brep,
        std::string_view message,
        absl::Span< const geode::uuid > lines )
    {
        for( const auto& line : brep.lines() )
        {
            if( absl::StrContains( message, line.id().string() )
                != absl::c_contains( lines, line.id() ) )
            {
                return false;
            }
        }
        return true;
    }

    geode::BRepBlocksTopologyInspectionResult inspect_blocks(
        const geode::BRep& brep )
    {
        return geode::BRepTopologyInspector{ brep }
            .inspect_brep_topology()
            .blocks;
    }

    std::vector< geode::uuid > box_surfaces(
        TwoCubesBuilder& cubes, const std::array< geode::index_t, 8 >& box )
    {
        // box vertex index: x + 2 * y + 4 * z
        std::vector< geode::uuid > surfaces;
        for( const auto& face :
            { std::array{ 0, 2, 3, 1 }, std::array{ 4, 5, 7, 6 },
                std::array{ 0, 1, 5, 4 }, std::array{ 2, 6, 7, 3 },
                std::array{ 0, 4, 6, 2 }, std::array{ 1, 3, 7, 5 } } )
        {
            surfaces.push_back( cubes
                    .surface( std::array{ box[face[0]], box[face[1]],
                        box[face[2]], box[face[3]] } )
                    .id() );
        }
        return surfaces;
    }

    geode::index_t nb_lines_with_incidences(
        const geode::BRep& brep, geode::index_t nb_incidences )
    {
        geode::index_t nb_lines{ 0 };
        for( const auto& line : brep.lines() )
        {
            if( brep.nb_incidences( line.id() ) == nb_incidences )
            {
                nb_lines++;
            }
        }
        return nb_lines;
    }

    // Closed box sharing no Corner nor Line with the two cubes
    std::vector< geode::uuid > separate_box_surfaces( TwoCubesBuilder& cubes )
    {
        std::array< geode::index_t, 8 > box{};
        for( const auto box_vertex : geode::LRange{ 8 } )
        {
            box[box_vertex] =
                cubes.corner( geode::Point3D{ { 3. + ( box_vertex % 2 ),
                    static_cast< double >( ( box_vertex / 2 ) % 2 ),
                    static_cast< double >( box_vertex / 4 ) } } );
        }
        return box_surfaces( cubes, box );
    }

    // Two closed boxes, side by side, sharing no Corner nor Line
    std::vector< geode::uuid > disjoint_boxes_surfaces( TwoCubesBuilder& cubes )
    {
        auto surfaces = box_surfaces(
            cubes, { cubes.vertex( 0, 0, 0 ), cubes.vertex( 1, 0, 0 ),
                       cubes.vertex( 0, 1, 0 ), cubes.vertex( 1, 1, 0 ),
                       cubes.vertex( 0, 0, 1 ), cubes.vertex( 1, 0, 1 ),
                       cubes.vertex( 0, 1, 1 ), cubes.vertex( 1, 1, 1 ) } );
        const auto second_surfaces = separate_box_surfaces( cubes );
        surfaces.insert(
            surfaces.end(), second_surfaces.begin(), second_surfaces.end() );
        return surfaces;
    }

    void test_disjoint_closed_boundaries()
    {
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            add_block( brep, builder, disjoint_boxes_surfaces( cubes ) );
            const auto& issues =
                inspect_blocks( brep ).blocks_with_not_closed_boundary_surfaces;
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 1
                    && !absl::StrContains( issues.string(), "open along Lines" )
                    && absl::StrContains(
                        issues.string(), "form several closed volumes" ),
                "[open boundaries] Block bounded by two disjoint closed boxes "
                "should be reported as several closed volumes: ",
                issues.string() );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            const auto surfaces = disjoint_boxes_surfaces( cubes );
            add_model_boundary( brep, builder, surfaces );
            // inspect_blocks() skips the ModelBoundaries check without an
            // active Block
            add_block( brep, builder,
                absl::Span< const geode::uuid >{ surfaces }.subspan( 0, 6 ) );
            const auto& issues =
                inspect_blocks( brep )
                    .model_boundaries_dont_form_a_closed_surface;
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 1
                    && !absl::StrContains( issues.string(), "open along Lines" )
                    && absl::StrContains(
                        issues.string(), "don't form a valid closed surface" ),
                "[open boundaries] ModelBoundaries made of two disjoint closed "
                "boxes should be reported as not a valid closed surface: ",
                issues.string() );
        }
    }

    void check_invalid_topology( const geode::BRep& brep,
        geode::index_t nb_expected_issues,
        const std::function< geode::index_t(
            const geode::BRepTopologyInspectionResult& ) >& nb_defects,
        std::string_view defect )
    {
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            nb_defects( result ) == nb_expected_issues
                && result.nb_issues() == nb_expected_issues,
            "[component validity] ", defect, ": there should be ",
            nb_expected_issues,
            " issues, all of this type: ", result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            !inspector.brep_topology_is_valid(), "[component validity] ",
            defect, ": the topology should not be valid" );
    }

    void check_valid_topology( const geode::BRep& brep,
        geode::index_t nb_not_meshed,
        std::string_view model )
    {
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.nb_issues() == nb_not_meshed
                && result.surfaces.surfaces_not_meshed.nb_issues()
                           + result.blocks.some_blocks_not_meshed.nb_issues()
                       == nb_not_meshed,
            "[component validity] ", model, ": there should be ", nb_not_meshed,
            " components without mesh and no other issue: ", result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.brep_topology_is_valid(), "[component validity] ", model,
            ": the topology should be valid" );
    }

    // The two cubes, each one in its own Block
    void build_two_blocks( geode::BRep& brep, TwoCubesBuilder& cubes )
    {
        geode::BRepBuilder builder{ brep };
        const auto outer = cubes.outer_surfaces();
        const auto& middle = cubes.surface(
            std::array{ cubes.vertex( 1, 0, 0 ), cubes.vertex( 1, 0, 1 ),
                cubes.vertex( 1, 1, 1 ), cubes.vertex( 1, 1, 0 ) } );
        for( const auto side : { 0, 1 } )
        {
            add_block( brep, builder,
                std::array{ outer[4 * side], outer[4 * side + 1],
                    outer[4 * side + 2], outer[4 * side + 3], outer[8 + side],
                    middle.id() } );
        }
    }

    const geode::Surface3D& add_inner_triangle( TwoCubesBuilder& cubes )
    {
        return cubes.surface_without_lines(
            std::array{ geode::Point3D{ { 0.5, 0.2, 0.2 } },
                geode::Point3D{ { 0.5, 0.8, 0.2 } },
                geode::Point3D{ { 0.5, 0.5, 0.8 } } },
            std::array< std::array< geode::index_t, 3 >, 1 >{
                { { 0, 1, 2 } } } );
    }

    // Block mesh made of a tetrahedron on each side of the triangle of its
    // boundary Surface
    void build_boundary_surface_inside_block( geode::BRep& brep )
    {
        constexpr geode::index_t NB_SURFACE_VERTICES{ 3 };
        const std::array< geode::Point3D, 5 > points{ geode::Point3D{
                                                          { 0, 0, 0 } },
            geode::Point3D{ { 1, 0, 0 } }, geode::Point3D{ { 0, 1, 0 } },
            geode::Point3D{ { 0, 0, 1 } }, geode::Point3D{ { 0, 0, -1 } } };
        geode::BRepBuilder builder{ brep };
        builder.create_unique_vertices( points.size() );
        const auto& block = brep.block( builder.add_block() );
        auto block_builder = builder.block_mesh_builder( block );
        for( const auto vertex : geode::Indices{ points } )
        {
            block_builder->create_point( points[vertex] );
            builder.set_unique_vertex(
                { block.component_id(), vertex }, vertex );
        }
        for( const auto& tetrahedron :
            { std::array< geode::index_t, 4 >{ 0, 1, 2, 3 },
                std::array< geode::index_t, 4 >{ 0, 2, 1, 4 } } )
        {
            block_builder->create_polyhedron( tetrahedron,
                { { 1, 3, 2 }, { 0, 2, 3 }, { 3, 1, 0 }, { 0, 1, 2 } } );
        }
        block_builder->compute_polyhedron_adjacencies();
        const auto& surface = brep.surface( builder.add_surface() );
        auto surface_builder = builder.surface_mesh_builder( surface );
        for( const auto vertex : geode::Range{ NB_SURFACE_VERTICES } )
        {
            surface_builder->create_point( points[vertex] );
            builder.set_unique_vertex(
                { surface.component_id(), vertex }, vertex );
        }
        surface_builder->create_polygon( { 0, 1, 2 } );
        builder.add_surface_block_boundary_relationship( surface, block );
    }

    void test_surface_polygons_issues_are_counted()
    {
        geode::BRep brep;
        build_boundary_surface_inside_block( brep );
        const geode::BRepTopologyInspector inspector{ brep };
        const auto surfaces = inspector.inspect_surfaces_topology();
        const auto& polygons =
            surfaces.surface_polygons_with_wrong_component_facets_around;
        geode::OpenGeodeInspectorInspectionException::test(
            polygons.nb_issues() == 1 && surfaces.nb_issues() == 1,
            "[surface polygons] The polygon should be counted in the ",
            surfaces.nb_issues(),
            " issues of the Surfaces: ", polygons.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            absl::StrContains( surfaces.string(), polygons.string() ),
            "[surface polygons] The polygon should be in the message: ",
            surfaces.string() );
    }

    // Defects of a whole component, on models whose unique vertices are valid
    void test_component_defects_make_topology_invalid()
    {
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            std::ignore = cubes.merged_block( {} );
            std::ignore =
                cubes.line( cubes.vertex( 0, 0, 0 ), cubes.vertex( 2, 1, 1 ) );
            check_invalid_topology(
                brep, 1,
                []( const auto& result ) {
                    return result.lines.lines_not_embedded_nor_incident
                        .nb_issues();
                },
                "Line neither embedded nor incident" );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            build_two_blocks( brep, cubes );
            geode::BRepBuilder builder{ brep };
            const auto& line =
                cubes.line( cubes.vertex( 0, 0, 0 ), cubes.vertex( 2, 1, 1 ) );
            for( const auto& block : brep.blocks() )
            {
                builder.add_line_block_internal_relationship( line, block );
            }
            check_invalid_topology(
                brep, 1,
                []( const auto& result ) {
                    return result.lines.lines_multiply_embedded.nb_issues();
                },
                "Line embedded in two Blocks" );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            const auto surfaces = cubes.outer_surfaces();
            geode::BRepBuilder builder{ brep };
            builder.remove_relation(
                boundary_lines( brep, surfaces[0] )[0], surfaces[0] );
            check_invalid_topology(
                brep, 1,
                []( const auto& result ) {
                    return result.lines
                        .line_edges_with_wrong_component_edges_around
                        .nb_issues();
                },
                "Line on the border of a Surface without relationship" );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            build_two_blocks( brep, cubes );
            const auto& surface = add_inner_triangle( cubes );
            geode::BRepBuilder builder{ brep };
            for( const auto& block : brep.blocks() )
            {
                builder.add_surface_block_internal_relationship(
                    surface, block );
            }
            check_invalid_topology(
                brep, 1,
                []( const auto& result ) {
                    return result.surfaces.surfaces_multiply_embedded
                        .nb_issues();
                },
                "Surface embedded in two Blocks" );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            std::ignore = cubes.merged_block( {} );
            std::ignore = add_inner_triangle( cubes );
            check_invalid_topology(
                brep, 3,
                []( const auto& result ) {
                    return result.blocks
                        .unique_vertices_linked_to_surface_with_wrong_relationship_to_blocks
                        .nb_issues();
                },
                "Surface in a Block without relationship" );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            const auto& fault = cubes.surface(
                std::array{ cubes.vertex( 1, 0, 0 ), cubes.vertex( 1, 0, 1 ),
                    cubes.vertex( 1, 1, 1 ), cubes.vertex( 1, 1, 0 ) } );
            std::ignore = cubes.merged_block( std::array{ fault.id() } );
            check_invalid_topology(
                brep, 1,
                []( const auto& result ) {
                    return result.blocks.blocks_split_by_internal_surfaces
                        .nb_issues();
                },
                "Block split by an internal Surface" );
        }
        {
            geode::BRep brep;
            build_boundary_surface_inside_block( brep );
            check_invalid_topology(
                brep, 1,
                []( const auto& result ) {
                    return result.surfaces
                        .surface_polygons_with_wrong_component_facets_around
                        .nb_issues();
                },
                "Boundary Surface inside the Block mesh" );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            auto surfaces = cubes.outer_surfaces();
            const auto separate_box = separate_box_surfaces( cubes );
            surfaces.insert(
                surfaces.end(), separate_box.begin(), separate_box.end() );
            add_block( brep, builder, surfaces );
            check_invalid_topology(
                brep, 1,
                []( const auto& result ) {
                    return result.blocks
                        .blocks_with_not_closed_boundary_surfaces.nb_issues();
                },
                "Block bounded by two disjoint boxes" );
        }
    }

    void check_not_closed_model_boundaries(
        const geode::BRep& brep, std::string_view defect )
    {
        check_invalid_topology(
            brep, 1,
            []( const auto& result ) {
                return result.blocks.model_boundaries_dont_form_a_closed_surface
                    .nb_issues();
            },
            defect );
    }

    // The Blocks are closed, only the ModelBoundaries differ
    void test_not_closed_model_boundaries_make_topology_invalid()
    {
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            const auto surfaces = cubes.outer_surfaces();
            add_block( brep, builder, surfaces );
            add_model_boundary( brep, builder, surfaces );
            check_valid_topology( brep, 0, "Closed ModelBoundaries" );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            const auto surfaces = cubes.outer_surfaces();
            add_block( brep, builder, surfaces );
            add_model_boundary( brep, builder, all_but_first( surfaces ) );
            check_not_closed_model_boundaries( brep, "Open ModelBoundaries" );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            for( const auto& surfaces :
                { cubes.outer_surfaces(), separate_box_surfaces( cubes ) } )
            {
                add_block( brep, builder, surfaces );
                add_model_boundary( brep, builder, surfaces );
            }
            check_not_closed_model_boundaries(
                brep, "ModelBoundaries closed in two connected components" );
        }
    }

    void test_components_without_mesh_keep_topology_valid()
    {
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            build_two_blocks( brep, cubes );
            check_valid_topology( brep, 0, "Two Blocks without mesh" );
            geode::BRepBuilder builder{ brep };
            const auto& block = *brep.blocks().begin();
            auto mesh_builder = builder.block_mesh_builder( block );
            for( const auto& point :
                { geode::Point3D{ { 0, 0, 0 } }, geode::Point3D{ { 1, 0, 0 } },
                    geode::Point3D{ { 0, 1, 0 } },
                    geode::Point3D{ { 0, 0, 1 } } } )
            {
                mesh_builder->create_point( point );
            }
            mesh_builder->create_polyhedron( { 0, 1, 2, 3 },
                { { 1, 3, 2 }, { 0, 2, 3 }, { 3, 1, 0 }, { 0, 1, 2 } } );
            const std::array unique_vertices{ cubes.vertex( 0, 0, 0 ),
                cubes.vertex( 1, 0, 0 ), cubes.vertex( 0, 1, 0 ),
                cubes.vertex( 0, 0, 1 ) };
            for( const auto vertex : geode::LIndices{ unique_vertices } )
            {
                builder.set_unique_vertex(
                    { block.component_id(), vertex }, unique_vertices[vertex] );
            }
            check_valid_topology( brep, 1, "One of the two Blocks meshed" );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            std::ignore = cubes.outer_surfaces();
            geode::BRepBuilder builder{ brep };
            std::ignore = builder.add_surface();
            check_valid_topology( brep, 1, "Surface without mesh" );
        }
    }

    // The mesh of the Surface is not cut along its internal Line
    void test_inactive_surface_has_no_issue()
    {
        geode::BRep brep;
        TwoCubesBuilder cubes{ brep };
        std::ignore = cubes.merged_block( {} );
        const std::array points{ geode::Point3D{ { 0.5, 0.5, 0.5 } },
            geode::Point3D{ { 0.5, 0.2, 0.2 } },
            geode::Point3D{ { 0.5, 0.8, 0.2 } },
            geode::Point3D{ { 0.5, 0.5, 0.8 } } };
        const std::array line_vertices{ cubes.corner( points[0] ),
            cubes.corner( points[1] ) };
        const auto& line = cubes.line( line_vertices[0], line_vertices[1] );
        geode::BRepBuilder builder{ brep };
        const auto& surface = brep.surface( builder.add_surface() );
        auto mesh_builder = builder.surface_mesh_builder( surface );
        for( const auto vertex : geode::LIndices{ points } )
        {
            mesh_builder->create_point( points[vertex] );
            builder.set_unique_vertex( { surface.component_id(), vertex },
                vertex < line_vertices.size()
                    ? line_vertices[vertex]
                    : builder.create_unique_vertex() );
        }
        mesh_builder->create_polygon( { 0, 1, 2 } );
        mesh_builder->create_polygon( { 0, 2, 3 } );
        mesh_builder->create_polygon( { 0, 3, 1 } );
        mesh_builder->compute_polygon_adjacencies();
        builder.add_line_surface_internal_relationship( line, surface );
        builder.set_surface_active( surface, false );
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.nb_issues() == 0,
            "[inactive surface] There should be no issue: ", result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.brep_topology_is_valid(),
            "[inactive surface] The topology should be valid" );
    }

    void test_open_boundaries()
    {
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            const auto outer = cubes.outer_surfaces();
            add_block( brep, builder, outer );
            add_model_boundary( brep, builder, outer );
            const auto result = inspect_blocks( brep );
            geode::OpenGeodeInspectorInspectionException::test(
                result.blocks_with_not_closed_boundary_surfaces.nb_issues()
                    == 0,
                "[open boundaries] Closed Block should not be reported: ",
                result.blocks_with_not_closed_boundary_surfaces.string() );
            geode::OpenGeodeInspectorInspectionException::test(
                result.model_boundaries_dont_form_a_closed_surface.nb_issues()
                    == 0,
                "[open boundaries] Closed ModelBoundaries should not be "
                "reported: ",
                result.model_boundaries_dont_form_a_closed_surface.string() );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            const auto outer = cubes.outer_surfaces();
            add_block( brep, builder, all_but_first( outer ) );
            add_model_boundary( brep, builder, outer );
            const auto result = inspect_blocks( brep );
            const auto& issues =
                result.blocks_with_not_closed_boundary_surfaces;
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 1
                    && absl::StrContains(
                        issues.string(), "boundary is open along Lines" )
                    && names_exactly_lines( brep, issues.string(),
                        boundary_lines( brep, outer[0] ) ),
                "[open boundaries] Block missing a boundary Surface should "
                "be reported along the Lines of this Surface: ",
                issues.string() );
            geode::OpenGeodeInspectorInspectionException::test(
                result.model_boundaries_dont_form_a_closed_surface.nb_issues()
                    == 0,
                "[open boundaries] Closed ModelBoundaries should not be "
                "reported: ",
                result.model_boundaries_dont_form_a_closed_surface.string() );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            const auto outer = cubes.outer_surfaces();
            add_block( brep, builder, all_but_first( outer ) );
            add_model_boundary( brep, builder, all_but_first( outer ) );
            const auto result = inspect_blocks( brep );
            geode::OpenGeodeInspectorInspectionException::test(
                result.blocks_with_not_closed_boundary_surfaces.nb_issues()
                    == 1,
                "[open boundaries] Block missing a boundary Surface should "
                "be reported: ",
                result.blocks_with_not_closed_boundary_surfaces.string() );
            const auto& issues =
                result.model_boundaries_dont_form_a_closed_surface;
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 1
                    && absl::StrContains( issues.string(),
                        "ModelBoundaries are open along Lines" )
                    && names_exactly_lines( brep, issues.string(),
                        boundary_lines( brep, outer[0] ) ),
                "[open boundaries] ModelBoundaries missing a Surface should be "
                "reported along the Lines of this Surface: ",
                issues.string() );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            auto surfaces = cubes.outer_surfaces();
            const auto middle =
                cubes
                    .surface( std::array{ cubes.vertex( 1, 0, 0 ),
                        cubes.vertex( 1, 0, 1 ), cubes.vertex( 1, 1, 1 ),
                        cubes.vertex( 1, 1, 0 ) } )
                    .id();
            surfaces.push_back( middle );
            add_block( brep, builder, surfaces );
            const auto middle_lines = boundary_lines( brep, middle );
            const auto& issues =
                inspect_blocks( brep ).blocks_with_not_closed_boundary_surfaces;
            // A free Line is the boundary of exactly one of the boundary
            // Surfaces: the Lines of the middle Surface bound three of them,
            // so this non manifold boundary is not reported as open.
            geode::OpenGeodeInspectorInspectionException::test(
                middle_lines.size() == 4
                    && !absl::StrContains(
                        issues.string(), "open along Lines" ),
                "[open boundaries] Block with 3 boundary Surfaces on a Line "
                "should not be reported as open along these Lines: ",
                issues.string() );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            const auto x1y2z0 = cubes.corner( geode::Point3D{ { 1, 2, 0 } } );
            const auto x2y2z0 = cubes.corner( geode::Point3D{ { 2, 2, 0 } } );
            const auto x1y2z1 = cubes.corner( geode::Point3D{ { 1, 2, 1 } } );
            const auto x2y2z1 = cubes.corner( geode::Point3D{ { 2, 2, 1 } } );
            auto surfaces = box_surfaces(
                cubes, { cubes.vertex( 0, 0, 0 ), cubes.vertex( 1, 0, 0 ),
                           cubes.vertex( 0, 1, 0 ), cubes.vertex( 1, 1, 0 ),
                           cubes.vertex( 0, 0, 1 ), cubes.vertex( 1, 0, 1 ),
                           cubes.vertex( 0, 1, 1 ), cubes.vertex( 1, 1, 1 ) } );
            const auto second_cube = box_surfaces(
                cubes, { cubes.vertex( 1, 1, 0 ), cubes.vertex( 2, 1, 0 ),
                           x1y2z0, x2y2z0, cubes.vertex( 1, 1, 1 ),
                           cubes.vertex( 2, 1, 1 ), x1y2z1, x2y2z1 } );
            surfaces.insert(
                surfaces.end(), second_cube.begin(), second_cube.end() );
            add_block( brep, builder, surfaces );
            add_model_boundary( brep, builder, surfaces );
            geode::OpenGeodeInspectorInspectionException::test(
                nb_lines_with_incidences( brep, 4 ) == 1,
                "[open boundaries] The two cubes should share one Line "
                "bounding 4 Surfaces" );
            const auto result = inspect_blocks( brep );
            geode::OpenGeodeInspectorInspectionException::test(
                result.blocks_with_not_closed_boundary_surfaces.nb_issues()
                    == 0,
                "[open boundaries] Block with 4 boundary Surfaces on a Line "
                "should not be reported: ",
                result.blocks_with_not_closed_boundary_surfaces.string() );
            geode::OpenGeodeInspectorInspectionException::test(
                result.model_boundaries_dont_form_a_closed_surface.nb_issues()
                    == 0,
                "[open boundaries] ModelBoundaries with 4 Surfaces on a Line "
                "should not be reported: ",
                result.model_boundaries_dont_form_a_closed_surface.string() );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            const auto outer = cubes.outer_surfaces();
            add_block( brep, builder, outer );
            add_model_boundary( brep, builder,
                absl::Span< const geode::uuid >{ outer }.subspan( 0, 5 ) );
            add_model_boundary( brep, builder,
                absl::Span< const geode::uuid >{ outer }.subspan( 4 ) );
            const auto& issues =
                inspect_blocks( brep )
                    .model_boundaries_dont_form_a_closed_surface;
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 0,
                "[open boundaries] Surface item of two ModelBoundaries should "
                "be counted once: ",
                issues.string() );
        }
        {
            geode::BRep brep;
            TwoCubesBuilder cubes{ brep };
            geode::BRepBuilder builder{ brep };
            const auto outer = cubes.outer_surfaces();
            add_block( brep, builder, outer );
            builder.set_surface_active( brep.surface( outer[0] ), false );
            const auto inactive_lines = boundary_lines( brep, outer[0] );
            const auto& issues =
                inspect_blocks( brep ).blocks_with_not_closed_boundary_surfaces;
            geode::OpenGeodeInspectorInspectionException::test(
                inactive_lines.size() == 4 && issues.nb_issues() == 1
                    && absl::StrContains(
                        issues.string(), "boundary is open along Lines" )
                    && names_exactly_lines(
                        brep, issues.string(), inactive_lines ),
                "[open boundaries] Block with an inactive boundary Surface "
                "should be reported along the Lines of this Surface: ",
                issues.string() );
        }
    }

    void test_link_beyond_component_mesh()
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        const std::array< geode::Point3D, 4 > points{
            geode::Point3D{ { 0, 0, 0 } }, geode::Point3D{ { 1, 0, 0 } },
            geode::Point3D{ { 0, 1, 0 } }, geode::Point3D{ { 0, 0, 1 } }
        };
        const auto& block = brep.block( builder.add_block() );
        auto block_builder = builder.block_mesh_builder( block );
        builder.create_unique_vertices( 4 );
        for( const auto v : geode::LRange{ 4 } )
        {
            const auto& corner = brep.corner( builder.add_corner() );
            builder.corner_mesh_builder( corner )->create_point( points[v] );
            builder.set_unique_vertex( { corner.component_id(), 0 }, v );
            block_builder->create_point( points[v] );
            builder.set_unique_vertex( { block.component_id(), v }, v );
        }
        block_builder->create_polyhedron( { 0, 1, 2, 3 },
            { { 1, 3, 2 }, { 0, 2, 3 }, { 3, 1, 0 }, { 0, 1, 2 } } );
        const auto& line = brep.line( builder.add_line() );
        auto line_builder = builder.line_mesh_builder( line );
        line_builder->create_point( points[0] );
        line_builder->create_point( points[1] );
        line_builder->create_edge( 0, 1 );
        builder.set_unique_vertex( { line.component_id(), 0 }, 0 );
        builder.set_unique_vertex( { line.component_id(), 1 }, 1 );
        builder.add_line_block_internal_relationship( line, block );
        std::ignore = block_builder->delete_polyhedra( { true } );
        std::ignore = block_builder->delete_isolated_vertices();
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.unique_vertices_linked_to_inexistant_cmv.nb_issues() == 4,
            "[link beyond mesh] Links to deleted Block vertices should be "
            "reported: ",
            result.string() );
    }

    void test_internal_line_ending_on_boundary_surface()
    {
        constexpr geode::index_t NB_VERTICES{ 5 };
        constexpr geode::index_t NB_SURFACE_VERTICES{ 4 };
        constexpr geode::index_t ON_SURFACE{ 3 };
        constexpr geode::index_t INSIDE_BLOCK{ 4 };
        const std::array< geode::Point3D, NB_VERTICES > points{
            geode::Point3D{ { 0, 0, 0 } }, geode::Point3D{ { 2, 0, 0 } },
            geode::Point3D{ { 0, 2, 0 } }, geode::Point3D{ { 0.5, 0.5, 0 } },
            geode::Point3D{ { 0.5, 0.5, 1 } }
        };
        const std::array< std::array< geode::index_t, 2 >, 3 > base_edges{
            { { 0, 1 }, { 1, 2 }, { 2, 0 } }
        };
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        builder.create_unique_vertices( NB_VERTICES );
        const auto& block = brep.block( builder.add_block() );
        auto block_builder = builder.block_mesh_builder( block );
        for( const auto vertex : geode::Range{ NB_VERTICES } )
        {
            block_builder->create_point( points[vertex] );
            builder.set_unique_vertex(
                { block.component_id(), vertex }, vertex );
        }
        for( const auto& edge : base_edges )
        {
            block_builder->create_polyhedron(
                { ON_SURFACE, edge[0], edge[1], INSIDE_BLOCK },
                { { 1, 3, 2 }, { 0, 2, 3 }, { 3, 1, 0 }, { 0, 1, 2 } } );
        }
        block_builder->compute_polyhedron_adjacencies();
        const auto& surface = brep.surface( builder.add_surface() );
        auto surface_builder = builder.surface_mesh_builder( surface );
        for( const auto vertex : geode::Range{ NB_SURFACE_VERTICES } )
        {
            surface_builder->create_point( points[vertex] );
            builder.set_unique_vertex(
                { surface.component_id(), vertex }, vertex );
        }
        for( const auto& edge : base_edges )
        {
            surface_builder->create_polygon( { ON_SURFACE, edge[0], edge[1] } );
        }
        surface_builder->compute_polygon_adjacencies();
        builder.add_surface_block_boundary_relationship( surface, block );
        const auto& line = brep.line( builder.add_line() );
        auto line_builder = builder.line_mesh_builder( line );
        line_builder->create_point( points[ON_SURFACE] );
        line_builder->create_point( points[INSIDE_BLOCK] );
        line_builder->create_edge( 0, 1 );
        builder.set_unique_vertex( { line.component_id(), 0 }, ON_SURFACE );
        builder.set_unique_vertex( { line.component_id(), 1 }, INSIDE_BLOCK );
        builder.add_line_block_internal_relationship( line, block );
        const auto& surface_corner = brep.corner( builder.add_corner() );
        builder.corner_mesh_builder( surface_corner )
            ->create_point( points[ON_SURFACE] );
        builder.set_unique_vertex(
            { surface_corner.component_id(), 0 }, ON_SURFACE );
        builder.add_corner_line_boundary_relationship( surface_corner, line );
        builder.add_corner_surface_internal_relationship(
            surface_corner, surface );
        const auto& block_corner = brep.corner( builder.add_corner() );
        builder.corner_mesh_builder( block_corner )
            ->create_point( points[INSIDE_BLOCK] );
        builder.set_unique_vertex(
            { block_corner.component_id(), 0 }, INSIDE_BLOCK );
        builder.add_corner_line_boundary_relationship( block_corner, line );
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        const auto& wrong_counts =
            result.blocks.unique_vertices_with_incorrect_block_cmvs_count;
        geode::OpenGeodeInspectorInspectionException::test(
            wrong_counts.nb_issues() == 0,
            "[line ending on boundary Surface] The end of a Line internal to "
            "the Block on a boundary Surface should have 1 Block vertex: ",
            wrong_counts.string() );
    }

    bool reports_line_end_without_corner( const geode::BRep& brep )
    {
        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        return has_message(
            result.lines.unique_vertices_linked_to_a_single_and_invalid_line,
            "is an end of Line" );
    }

    void test_internal_line_end_without_corner()
    {
        constexpr geode::index_t NB_BORDER_VERTICES{ 4 };
        constexpr geode::index_t LINE_START{ 0 };
        constexpr geode::index_t LINE_END{ 4 };
        const std::array< geode::Point3D, NB_BORDER_VERTICES + 1 > points{
            geode::Point3D{ { 0, 0, 0 } }, geode::Point3D{ { 1, 0, 0 } },
            geode::Point3D{ { 1, 1, 0 } }, geode::Point3D{ { 0, 1, 0 } },
            geode::Point3D{ { 0.5, 0.5, 0 } }
        };
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        builder.create_unique_vertices( points.size() );
        const auto& surface = brep.surface( builder.add_surface() );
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
        const auto& line = brep.line( builder.add_line() );
        auto line_builder = builder.line_mesh_builder( line );
        line_builder->create_point( points[LINE_START] );
        line_builder->create_point( points[LINE_END] );
        line_builder->create_edge( 0, 1 );
        builder.set_unique_vertex( { line.component_id(), 0 }, LINE_START );
        builder.set_unique_vertex( { line.component_id(), 1 }, LINE_END );
        builder.add_line_surface_internal_relationship( line, surface );
        const auto& start_corner = brep.corner( builder.add_corner() );
        builder.corner_mesh_builder( start_corner )
            ->create_point( points[LINE_START] );
        builder.set_unique_vertex(
            { start_corner.component_id(), 0 }, LINE_START );
        builder.add_corner_line_boundary_relationship( start_corner, line );
        geode::OpenGeodeInspectorInspectionException::test(
            reports_line_end_without_corner( brep ),
            "[line end without corner] The free end of the internal Line "
            "should be reported" );

        const auto& end_corner = brep.corner( builder.add_corner() );
        builder.corner_mesh_builder( end_corner )
            ->create_point( points[LINE_END] );
        builder.set_unique_vertex( { end_corner.component_id(), 0 }, LINE_END );
        builder.add_corner_line_boundary_relationship( end_corner, line );
        builder.add_corner_surface_internal_relationship( end_corner, surface );
        geode::OpenGeodeInspectorInspectionException::test(
            !reports_line_end_without_corner( brep ),
            "[line end without corner] A Line end on a Corner should not be "
            "reported" );
    }

    constexpr geode::index_t NB_TRIANGLE_VERTICES{ 3 };

    geode::Point3D triangle_point( geode::index_t unique_vertex )
    {
        const std::array< geode::Point3D, NB_TRIANGLE_VERTICES > points{
            geode::Point3D{ { 0, 0, 0 } }, geode::Point3D{ { 1, 0, 0 } },
            geode::Point3D{ { 0, 1, 0 } }
        };
        return points[unique_vertex];
    }

    const geode::Line3D& create_line( const geode::BRep& brep,
        geode::BRepBuilder& builder,
        absl::Span< const geode::index_t > path )
    {
        const auto& line = brep.line( builder.add_line() );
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

    void add_boundary_corner( const geode::BRep& brep,
        geode::BRepBuilder& builder,
        const geode::Line3D& line,
        geode::index_t unique_vertex )
    {
        const auto& corner = brep.corner( builder.add_corner() );
        builder.corner_mesh_builder( corner )->create_point(
            triangle_point( unique_vertex ) );
        builder.set_unique_vertex(
            { corner.component_id(), 0 }, unique_vertex );
        builder.add_corner_line_boundary_relationship( corner, line );
    }

    geode::InspectionIssues< geode::index_t > corner_line_issues(
        const geode::BRep& brep )
    {
        const geode::BRepTopologyInspector inspector{ brep };
        return inspector.inspect_brep_topology()
            .corners.unique_vertices_linked_to_not_boundary_line_corner;
    }

    void test_corner_line_vertices_count()
    {
        {
            geode::BRep brep;
            geode::BRepBuilder builder{ brep };
            builder.create_unique_vertices( NB_TRIANGLE_VERTICES );
            const auto& line = create_line( brep, builder, { 0, 1, 2 } );
            add_boundary_corner( brep, builder, line, 0 );
            add_boundary_corner( brep, builder, line, 2 );
            const auto issues = corner_line_issues( brep );
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 0,
                "[corner line vertices] An open Line with one vertex on each "
                "boundary Corner should not be reported: ",
                issues.string() );
        }
        {
            geode::BRep brep;
            geode::BRepBuilder builder{ brep };
            builder.create_unique_vertices( NB_TRIANGLE_VERTICES );
            const auto& line = create_line( brep, builder, { 0, 1, 2, 0 } );
            add_boundary_corner( brep, builder, line, 0 );
            const auto issues = corner_line_issues( brep );
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 0,
                "[corner line vertices] A closed Line with both ends on its "
                "Corner should not be reported: ",
                issues.string() );
        }
        {
            geode::BRep brep;
            geode::BRepBuilder builder{ brep };
            builder.create_unique_vertices( NB_TRIANGLE_VERTICES );
            const auto& line = create_line( brep, builder, { 0, 1, 2 } );
            builder.line_mesh_builder( line )->create_edge( 2, 0 );
            add_boundary_corner( brep, builder, line, 0 );
            const auto issues = corner_line_issues( brep );
            geode::OpenGeodeInspectorInspectionException::test(
                issues.nb_issues() == 0,
                "[corner line vertices] A closed Line meshed as a loop should "
                "not be reported: ",
                issues.string() );
        }
        {
            geode::BRep brep;
            geode::BRepBuilder builder{ brep };
            builder.create_unique_vertices( NB_TRIANGLE_VERTICES );
            const auto& line = create_line( brep, builder, { 0, 1, 2, 0 } );
            add_boundary_corner( brep, builder, line, 0 );
            add_boundary_corner( brep, builder, line, 1 );
            const auto issues = corner_line_issues( brep );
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
            geode::BRep brep;
            geode::BRepBuilder builder{ brep };
            builder.create_unique_vertices( NB_TRIANGLE_VERTICES );
            const auto& line = create_line( brep, builder, { 0, 1 } );
            add_boundary_corner( brep, builder, line, 0 );
            add_boundary_corner( brep, builder, line, 1 );
            add_boundary_corner( brep, builder, line, 2 );
            const auto issues = corner_line_issues( brep );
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

    geode::Point3D line_point( geode::index_t unique_vertex )
    {
        return geode::Point3D{ { static_cast< double >( unique_vertex ), 0,
            0 } };
    }

    const geode::Line3D& add_line_through( const geode::BRep& brep,
        geode::BRepBuilder& builder,
        absl::Span< const geode::index_t > path )
    {
        const auto& line = brep.line( builder.add_line() );
        auto line_builder = builder.line_mesh_builder( line );
        for( const auto vertex : geode::Indices{ path } )
        {
            line_builder->create_point( line_point( path[vertex] ) );
            builder.set_unique_vertex(
                { line.component_id(), vertex }, path[vertex] );
            if( vertex != 0 )
            {
                line_builder->create_edge( vertex - 1, vertex );
            }
        }
        return line;
    }

    const geode::Surface3D& add_triangulated_surface( const geode::BRep& brep,
        geode::BRepBuilder& builder,
        absl::Span< const geode::index_t > unique_vertices,
        absl::Span< const std::array< geode::index_t, 3 > > triangles )
    {
        const auto& surface = brep.surface( builder.add_surface() );
        auto mesh_builder = builder.surface_mesh_builder( surface );
        for( const auto vertex : geode::Indices{ unique_vertices } )
        {
            mesh_builder->create_point( line_point( unique_vertices[vertex] ) );
            builder.set_unique_vertex(
                { surface.component_id(), vertex }, unique_vertices[vertex] );
        }
        for( const auto& triangle : triangles )
        {
            mesh_builder->create_polygon( triangle );
        }
        mesh_builder->compute_polygon_adjacencies();
        return surface;
    }

    // Only the Block mesh vertices matter to the count of Block cmvs
    const geode::Block3D& add_block_vertices( const geode::BRep& brep,
        geode::BRepBuilder& builder,
        absl::Span< const geode::index_t > unique_vertices )
    {
        const auto& block = brep.block( builder.add_block() );
        auto mesh_builder = builder.block_mesh_builder( block );
        for( const auto vertex : geode::Indices{ unique_vertices } )
        {
            mesh_builder->create_point( line_point( unique_vertices[vertex] ) );
            builder.set_unique_vertex(
                { block.component_id(), vertex }, unique_vertices[vertex] );
        }
        return block;
    }

    std::optional< std::string > block_cmvs_count_issue(
        const geode::BRep& brep, geode::index_t unique_vertex )
    {
        const geode::BRepBlocksTopology inspector{ brep };
        return inspector.unique_vertex_block_cmvs_count_is_incorrect(
            unique_vertex );
    }

    // Internal Surfaces 0 and 1 meet on a Line inside the Block, Surface 2
    // is bounded by the same Line and is either inactive or internal too
    void test_block_cmvs_on_line_of_inactive_surface()
    {
        for( const bool third_surface_active : { false, true } )
        {
            geode::BRep brep;
            geode::BRepBuilder builder{ brep };
            builder.create_unique_vertices( 6 );
            const auto& line = add_line_through(
                brep, builder, std::array< geode::index_t, 3 >{ 0, 1, 2 } );
            // One Block cmv on each side of each active Surface
            const auto& block = add_block_vertices( brep, builder,
                std::vector< geode::index_t >(
                    third_surface_active ? 3 : 2, 1 ) );
            for( const geode::index_t apex : { 3, 4, 5 } )
            {
                const auto& surface = add_triangulated_surface( brep, builder,
                    std::array< geode::index_t, 4 >{ 0, 1, 2, apex },
                    std::array{ std::array< geode::index_t, 3 >{ 0, 1, 3 },
                        std::array< geode::index_t, 3 >{ 1, 2, 3 } } );
                builder.add_line_surface_boundary_relationship( line, surface );
                if( apex == 5 && !third_surface_active )
                {
                    builder.set_surface_active( surface, false );
                    continue;
                }
                builder.add_surface_block_internal_relationship(
                    surface, block );
            }
            const auto issue = block_cmvs_count_issue( brep, 1 );
            geode::OpenGeodeInspectorInspectionException::test( !issue,
                "[block cmvs] Line bounding ",
                third_surface_active ? "three internal Surfaces"
                                     : "two internal Surfaces and an "
                                       "inactive one",
                " should not be reported: ", issue.value_or( "" ) );
        }
    }

    // Inactive Surfaces internal to the Block are counted like active ones
    // around the Line: one Surface with a free border, or two Surfaces
    // meeting on the Line
    void test_block_cmvs_on_line_of_inactive_internal_surfaces()
    {
        for( const geode::index_t nb_surfaces : { 1, 2 } )
        {
            geode::BRep brep;
            geode::BRepBuilder builder{ brep };
            builder.create_unique_vertices( 5 );
            const auto& line = add_line_through(
                brep, builder, std::array< geode::index_t, 3 >{ 0, 1, 2 } );
            const auto& block = add_block_vertices( brep, builder,
                std::vector< geode::index_t >( nb_surfaces, 1 ) );
            for( const auto surface_id : geode::Range{ nb_surfaces } )
            {
                const auto& surface = add_triangulated_surface( brep, builder,
                    std::array< geode::index_t, 4 >{ 0, 1, 2, 3 + surface_id },
                    std::array{ std::array< geode::index_t, 3 >{ 0, 1, 3 },
                        std::array< geode::index_t, 3 >{ 1, 2, 3 } } );
                builder.add_line_surface_boundary_relationship( line, surface );
                builder.add_surface_block_internal_relationship(
                    surface, block );
                builder.set_surface_active( surface, false );
            }
            const auto issue = block_cmvs_count_issue( brep, 1 );
            geode::OpenGeodeInspectorInspectionException::test( !issue,
                "[block cmvs] Line bounding ", nb_surfaces,
                " inactive internal Surfaces should not be reported: ",
                issue.value_or( "" ) );
        }
    }

    // Unique vertex 0 is a Corner on the border of an internal Surface,
    // boundary of the open Lines 0-1 and 0-2, and internal to the closed
    // Line 0-3-4-0. With pinched_surface, the Surface has a polygon on the
    // open Lines and another one on the closed Line, otherwise only one
    // polygon on the closed Line.
    geode::BRep closed_line_at_corner_model(
        bool pinched_surface, geode::index_t nb_block_cmvs )
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        builder.create_unique_vertices( 5 );
        const auto& corner = brep.corner( builder.add_corner() );
        builder.corner_mesh_builder( corner )->create_point( line_point( 0 ) );
        builder.set_unique_vertex( { corner.component_id(), 0 }, 0 );
        const auto& block = add_block_vertices(
            brep, builder, std::vector< geode::index_t >( nb_block_cmvs, 0 ) );
        const auto& surface =
            pinched_surface
                ? add_triangulated_surface( brep, builder,
                      std::array< geode::index_t, 6 >{ 0, 1, 2, 0, 3, 4 },
                      std::array{ std::array< geode::index_t, 3 >{ 0, 1, 2 },
                          std::array< geode::index_t, 3 >{ 3, 4, 5 } } )
                : add_triangulated_surface( brep, builder,
                      std::array< geode::index_t, 3 >{ 0, 3, 4 },
                      std::array< std::array< geode::index_t, 3 >, 1 >{
                          { { 0, 1, 2 } } } );
        builder.add_surface_block_internal_relationship( surface, block );
        const auto& closed_line = add_line_through(
            brep, builder, std::array< geode::index_t, 4 >{ 0, 3, 4, 0 } );
        builder.add_line_surface_boundary_relationship( closed_line, surface );
        builder.add_corner_line_internal_relationship( corner, closed_line );
        if( pinched_surface )
        {
            for( const geode::index_t end : { 1, 2 } )
            {
                const auto& line = add_line_through(
                    brep, builder, std::array< geode::index_t, 2 >{ 0, end } );
                builder.add_line_surface_boundary_relationship( line, surface );
                builder.add_corner_line_boundary_relationship( corner, line );
            }
        }
        return brep;
    }

    void test_block_cmvs_on_closed_line_at_corner()
    {
        const auto pinched =
            block_cmvs_count_issue( closed_line_at_corner_model( true, 1 ), 0 );
        geode::OpenGeodeInspectorInspectionException::test( !pinched,
            "[block cmvs] Corner where an internal Surface touches itself, "
            "between open Lines and a closed Line, should not be reported: ",
            pinched.value_or( "" ) );
        const auto disc = block_cmvs_count_issue(
            closed_line_at_corner_model( false, 1 ), 0 );
        geode::OpenGeodeInspectorInspectionException::test( !disc,
            "[block cmvs] Corner internal to the closed Line bounding an "
            "internal Surface should not be reported: ",
            disc.value_or( "" ) );
        geode::OpenGeodeInspectorInspectionException::test(
            block_cmvs_count_issue( closed_line_at_corner_model( true, 2 ), 0 )
                .has_value(),
            "[block cmvs] Block cut at the free border of an internal "
            "Surface should be reported" );
    }

    // The Line starts and ends on the returned Corner, at path.front()
    const geode::Corner3D& add_closed_boundary_line( const geode::BRep& brep,
        geode::BRepBuilder& builder,
        const geode::Surface3D& surface,
        absl::Span< const geode::index_t > path )
    {
        const auto& line = add_line_through( brep, builder, path );
        builder.add_line_surface_boundary_relationship( line, surface );
        const auto& corner = brep.corner( builder.add_corner() );
        builder.corner_mesh_builder( corner )->create_point(
            line_point( path.front() ) );
        builder.set_unique_vertex( { corner.component_id(), 0 }, path.front() );
        builder.add_corner_line_boundary_relationship( corner, line );
        return corner;
    }

    // A square Surface 0-1-2-3 and a triangle Surface 4-5-6, each bounded by a
    // closed Line, have only unique vertex 4 in common: the center of the
    // square is on the Line of the triangle
    geode::BRep touching_surfaces_model(
        const std::array< geode::index_t, 4 >& triangle_path,
        bool corner_internal_to_square )
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        builder.create_unique_vertices( 7 );
        const auto& square = add_triangulated_surface( brep, builder,
            std::array< geode::index_t, 5 >{ 0, 1, 2, 3, 4 },
            std::array{ std::array< geode::index_t, 3 >{ 0, 1, 4 },
                std::array< geode::index_t, 3 >{ 1, 2, 4 },
                std::array< geode::index_t, 3 >{ 2, 3, 4 },
                std::array< geode::index_t, 3 >{ 3, 0, 4 } } );
        add_closed_boundary_line( brep, builder, square,
            std::array< geode::index_t, 5 >{ 0, 1, 2, 3, 0 } );
        const auto& triangle = add_triangulated_surface( brep, builder,
            std::array< geode::index_t, 3 >{ 4, 5, 6 },
            std::array< std::array< geode::index_t, 3 >, 1 >{
                { { 0, 1, 2 } } } );
        const auto& corner =
            add_closed_boundary_line( brep, builder, triangle, triangle_path );
        if( corner_internal_to_square )
        {
            builder.add_corner_surface_internal_relationship( corner, square );
        }
        return brep;
    }

    void test_closed_line_touching_surface()
    {
        const auto internal_corner =
            touching_surfaces_model( { 4, 5, 6, 4 }, true );
        const geode::BRepTopologyInspector inspector{ internal_corner };
        const auto result = inspector.inspect_brep_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.nb_issues() == 0,
            "[closed line touching surface] A closed Line touching a Surface "
            "by a Corner internal to this Surface should not be reported: ",
            result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.brep_topology_is_valid(),
            "[closed line touching surface] The topology of a BRep where a "
            "closed Line touches a Surface by a Corner internal to this "
            "Surface should be valid" );

        const auto unrelated_corner =
            touching_surfaces_model( { 4, 5, 6, 4 }, false );
        geode::OpenGeodeInspectorInspectionException::test(
            geode::BRepLinesTopology{ unrelated_corner }
                .vertex_is_part_of_invalid_single_line( 4 )
                .has_value(),
            "[closed line touching surface] A closed Line touching a Surface "
            "by a Corner not internal to this Surface should be reported" );

        const auto no_corner = touching_surfaces_model( { 5, 6, 4, 5 }, false );
        geode::OpenGeodeInspectorInspectionException::test(
            geode::BRepLinesTopology{ no_corner }
                .vertex_is_part_of_invalid_single_line( 4 )
                .has_value(),
            "[closed line touching surface] A closed Line touching a Surface "
            "without any Corner should be reported" );
    }

    bool same_lines( absl::Span< const geode::uuid > lines,
        absl::Span< const geode::uuid > expected )
    {
        if( lines.size() != expected.size() )
        {
            return false;
        }
        for( const auto& line : expected )
        {
            if( !absl::c_contains( lines, line ) )
            {
                return false;
            }
        }
        return true;
    }

    // The outer Surfaces of the two cubes are the boundaries of one Block and
    // the items of two ModelBoundaries
    struct ClosedCubes
    {
        explicit ClosedCubes( geode::BRep& brep )
        {
            TwoCubesBuilder cubes{ brep };
            surfaces = cubes.outer_surfaces();
            geode::BRepBuilder builder{ brep };
            block = builder.add_block();
            model_boundaries = { builder.add_model_boundary(),
                builder.add_model_boundary() };
            for( const auto surface_index : geode::Indices{ surfaces } )
            {
                const auto& surface = brep.surface( surfaces[surface_index] );
                builder.add_surface_block_boundary_relationship(
                    surface, brep.block( block ) );
                builder.add_surface_in_model_boundary( surface,
                    brep.model_boundary(
                        model_boundaries[surface_index < 4 ? 0 : 1] ) );
            }
        }

        std::vector< geode::uuid > surfaces;
        geode::uuid block;
        std::array< geode::uuid, 2 > model_boundaries;
    };

    void check_boundary_free_lines( const geode::BRep& brep,
        const geode::uuid& block_id,
        absl::Span< const geode::uuid > block_expected,
        absl::Span< const geode::uuid > model_expected,
        std::string_view label )
    {
        const geode::BRepBlocksTopology blocks_topology{ brep };
        const geode::BRepTopologyInspector inspector{ brep };
        const auto& block = brep.block( block_id );
        const auto block_lines =
            blocks_topology.block_boundary_free_lines( block );
        geode::OpenGeodeInspectorInspectionException::test(
            same_lines( block_lines, block_expected ), "[free lines] ", label,
            ": wrong free Lines of the Block boundaries (", block_lines.size(),
            " instead of ", block_expected.size(), ")" );
        geode::OpenGeodeInspectorInspectionException::test(
            blocks_topology.block_boundaries_are_closed( block )
                == block_expected.empty(),
            "[free lines] ", label, ": wrong closure of the Block boundaries" );
        geode::OpenGeodeInspectorInspectionException::test(
            blocks_topology.block_boundary_free_lines( block ) == block_lines,
            "[free lines] ", label,
            ": the order of the free Lines of the Block boundaries should be "
            "stable" );
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.block_boundary_free_lines( block ) == block_lines
                && inspector.block_boundaries_are_closed( block )
                       == block_expected.empty(),
            "[free lines] ", label,
            ": wrong Block result from the BRepTopologyInspector" );
        const auto model_lines = blocks_topology.model_boundaries_free_lines();
        geode::OpenGeodeInspectorInspectionException::test(
            same_lines( model_lines, model_expected ), "[free lines] ", label,
            ": wrong free Lines of the ModelBoundaries (", model_lines.size(),
            " instead of ", model_expected.size(), ")" );
        geode::OpenGeodeInspectorInspectionException::test(
            blocks_topology.model_boundaries_are_closed()
                == model_expected.empty(),
            "[free lines] ", label, ": wrong closure of the ModelBoundaries" );
        geode::OpenGeodeInspectorInspectionException::test(
            blocks_topology.model_boundaries_free_lines() == model_lines,
            "[free lines] ", label,
            ": the order of the free Lines of the ModelBoundaries should be "
            "stable" );
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.model_boundaries_free_lines() == model_lines
                && inspector.model_boundaries_are_closed()
                       == model_expected.empty(),
            "[free lines] ", label,
            ": wrong ModelBoundaries result from the BRepTopologyInspector" );
    }

    // The Block boundary ignores the inactive components; the ModelBoundaries
    // describe the whole model, so they count every one. Where both agree,
    // one expected set is enough.
    void check_boundary_free_lines( const geode::BRep& brep,
        const geode::uuid& block_id,
        absl::Span< const geode::uuid > expected,
        std::string_view label )
    {
        check_boundary_free_lines( brep, block_id, expected, expected, label );
    }

    void test_closed_boundaries_free_lines()
    {
        geode::BRep closed;
        const ClosedCubes cubes{ closed };
        geode::OpenGeodeInspectorInspectionException::test(
            closed.nb_boundaries( cubes.block ) == 10,
            "[free lines] The Block should have 10 boundary Surfaces" );
        check_boundary_free_lines( closed, cubes.block, {}, "closed" );

        geode::BRep three_surfaces_around_lines;
        {
            TwoCubesBuilder builder{ three_surfaces_around_lines };
            const auto& fault = builder.surface( std::array{
                builder.vertex( 1, 0, 0 ), builder.vertex( 1, 0, 1 ),
                builder.vertex( 1, 1, 1 ), builder.vertex( 1, 1, 0 ) } );
            const auto& block = builder.merged_block( {} );
            geode::BRepBuilder brep_builder{ three_surfaces_around_lines };
            const auto& model_boundary =
                three_surfaces_around_lines.model_boundary(
                    brep_builder.add_model_boundary() );
            brep_builder.add_surface_block_boundary_relationship(
                fault, block );
            for( const auto& surface :
                three_surfaces_around_lines.boundaries( block ) )
            {
                brep_builder.add_surface_in_model_boundary(
                    surface, model_boundary );
            }
            check_boundary_free_lines( three_surfaces_around_lines, block.id(),
                {}, "three Surfaces around Lines" );
        }
    }

    void test_removed_surface_free_lines()
    {
        geode::BRep holed;
        const ClosedCubes cubes{ holed };
        geode::BRepBuilder builder{ holed };
        const auto hole_lines = boundary_lines( holed, cubes.surfaces[0] );
        geode::OpenGeodeInspectorInspectionException::test(
            hole_lines.size() == 4,
            "[free lines] The removed Surface should have 4 Lines" );
        builder.remove_surface( holed.surface( cubes.surfaces[0] ) );
        check_boundary_free_lines(
            holed, cubes.block, hole_lines, "one Surface removed" );

        // Order: boundary Surfaces of the Block, then their boundary Lines
        std::vector< geode::uuid > ordered_lines;
        for( const auto& surface :
            holed.boundaries( holed.block( cubes.block ) ) )
        {
            for( const auto& line : holed.boundaries( surface ) )
            {
                if( absl::c_contains( hole_lines, line.id() )
                    && !absl::c_contains( ordered_lines, line.id() ) )
                {
                    ordered_lines.push_back( line.id() );
                }
            }
        }
        const geode::BRepBlocksTopology blocks_topology{ holed };
        geode::OpenGeodeInspectorInspectionException::test(
            blocks_topology.block_boundary_free_lines(
                holed.block( cubes.block ) )
                == ordered_lines,
            "[free lines] The free Lines should be in the order they are "
            "first met" );

        const geode::BRepTopologyInspector inspector{ holed };
        const auto result = inspector.inspect_brep_topology();
        const auto& block_issues =
            result.blocks.blocks_with_not_closed_boundary_surfaces;
        const auto& model_boundary_issues =
            result.blocks.model_boundaries_dont_form_a_closed_surface;
        geode::OpenGeodeInspectorInspectionException::test(
            block_issues.nb_issues() == 1
                && names_exactly_lines(
                    holed, block_issues.string(), hole_lines )
                && model_boundary_issues.nb_issues() == 1
                && names_exactly_lines(
                    holed, model_boundary_issues.string(), hole_lines )
                && result.blocks.wrong_block_boundary_surface.nb_issues() == 1,
            "[free lines] The holed model should be reported open along the "
            "Lines of the removed Surface: ",
            result.blocks.string() );

        // A Surface is counted once, whatever the number of ModelBoundaries
        // it belongs to
        for( const auto surface_index : geode::Range{ 1, 4 } )
        {
            builder.add_surface_in_model_boundary(
                holed.surface( cubes.surfaces[surface_index] ),
                holed.model_boundary( cubes.model_boundaries[1] ) );
        }
        check_boundary_free_lines(
            holed, cubes.block, hole_lines, "Surfaces in two ModelBoundaries" );

        builder.set_line_active( holed.line( hole_lines[0] ), false );
        check_boundary_free_lines( holed, cubes.block,
            absl::MakeConstSpan( hole_lines ).subspan( 1 ), hole_lines,
            "inactive Line" );
    }

    void test_two_removed_surfaces_free_lines()
    {
        geode::BRep holed;
        const ClosedCubes cubes{ holed };
        // The bottom Surfaces of the two cubes share one Line
        const auto first_lines = boundary_lines( holed, cubes.surfaces[0] );
        const auto second_lines = boundary_lines( holed, cubes.surfaces[4] );
        std::vector< geode::uuid > hole_lines;
        for( const auto& line : first_lines )
        {
            if( !absl::c_contains( second_lines, line ) )
            {
                hole_lines.push_back( line );
            }
        }
        for( const auto& line : second_lines )
        {
            if( !absl::c_contains( first_lines, line ) )
            {
                hole_lines.push_back( line );
            }
        }
        geode::OpenGeodeInspectorInspectionException::test(
            hole_lines.size() == 6,
            "[free lines] The hole of two Surfaces should have 6 Lines" );
        geode::BRepBuilder builder{ holed };
        builder.remove_surface( holed.surface( cubes.surfaces[0] ) );
        builder.remove_surface( holed.surface( cubes.surfaces[4] ) );
        check_boundary_free_lines(
            holed, cubes.block, hole_lines, "two adjacent Surfaces removed" );
    }

    void test_inactive_surface_free_lines()
    {
        geode::BRep holed;
        const ClosedCubes cubes{ holed };
        geode::BRepBuilder builder{ holed };
        builder.set_surface_active( holed.surface( cubes.surfaces[0] ), false );
        check_boundary_free_lines( holed, cubes.block,
            boundary_lines( holed, cubes.surfaces[0] ), {},
            "inactive Surface" );
    }

    void test_no_boundary_surface_free_lines()
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        const auto block_id = builder.add_block();
        check_boundary_free_lines(
            brep, block_id, {}, "no boundary Surface nor ModelBoundary" );
        std::ignore = builder.add_model_boundary();
        check_boundary_free_lines( brep, block_id, {}, "empty ModelBoundary" );
    }

    struct TubeOptions
    {
        bool side_meshed;
        bool seam_meshed;
        bool seam_linked;
    };

    struct Tube
    {
        geode::uuid block;
        geode::uuid seam;
    };

    // Triangular prism: two caps and one side Surface closed along a seam
    // Line, which has the side Surface on both sides
    Tube build_tube( geode::BRep& brep, const TubeOptions& options )
    {
        constexpr geode::index_t NB_RING_VERTICES{ 3 };
        const std::array< geode::Point3D, 2 * NB_RING_VERTICES > points{
            geode::Point3D{ { 0, 0, 0 } }, geode::Point3D{ { 1, 0, 0 } },
            geode::Point3D{ { 0, 1, 0 } }, geode::Point3D{ { 0, 0, 1 } },
            geode::Point3D{ { 1, 0, 1 } }, geode::Point3D{ { 0, 1, 1 } }
        };
        geode::BRepBuilder builder{ brep };
        builder.create_unique_vertices( points.size() );
        const auto add_line = [&brep, &builder, &points]( geode::index_t first,
                                  geode::index_t second, bool meshed,
                                  bool linked ) -> const geode::Line3D& {
            const auto& line = brep.line( builder.add_line() );
            auto line_builder = builder.line_mesh_builder( line );
            line_builder->create_point( points[first] );
            line_builder->create_point( points[second] );
            if( meshed )
            {
                line_builder->create_edge( 0, 1 );
            }
            if( linked )
            {
                builder.set_unique_vertex( { line.component_id(), 0 }, first );
                builder.set_unique_vertex( { line.component_id(), 1 }, second );
            }
            return line;
        };
        const auto& block = brep.block( builder.add_block() );
        const auto& model_boundary =
            brep.model_boundary( builder.add_model_boundary() );
        const auto& seam = add_line(
            0, NB_RING_VERTICES, options.seam_meshed, options.seam_linked );
        const auto& side = brep.surface( builder.add_surface() );
        builder.add_line_surface_boundary_relationship( seam, side );
        builder.add_surface_block_boundary_relationship( side, block );
        builder.add_surface_in_model_boundary( side, model_boundary );
        if( options.side_meshed )
        {
            auto side_builder = builder.surface_mesh_builder( side );
            // Each ring starts and ends on the seam, whose vertices are
            // duplicated
            for( const geode::index_t level : { 0, 1 } )
            {
                for( const auto ring_vertex :
                    geode::Range{ NB_RING_VERTICES + 1 } )
                {
                    const auto unique_vertex = level * NB_RING_VERTICES
                                               + ring_vertex % NB_RING_VERTICES;
                    const auto vertex =
                        side_builder->create_point( points[unique_vertex] );
                    builder.set_unique_vertex(
                        { side.component_id(), vertex }, unique_vertex );
                }
            }
            for( const auto ring_vertex : geode::Range{ NB_RING_VERTICES } )
            {
                const auto top_vertex = ring_vertex + NB_RING_VERTICES + 1;
                side_builder->create_polygon( { ring_vertex, ring_vertex + 1,
                    top_vertex + 1, top_vertex } );
            }
            side_builder->compute_polygon_adjacencies();
        }
        for( const geode::index_t level : { 0, 1 } )
        {
            const auto& cap = brep.surface( builder.add_surface() );
            auto cap_builder = builder.surface_mesh_builder( cap );
            for( const auto ring_vertex : geode::Range{ NB_RING_VERTICES } )
            {
                const auto unique_vertex =
                    level * NB_RING_VERTICES + ring_vertex;
                const auto vertex =
                    cap_builder->create_point( points[unique_vertex] );
                builder.set_unique_vertex(
                    { cap.component_id(), vertex }, unique_vertex );
                const auto& line = add_line( unique_vertex,
                    level * NB_RING_VERTICES
                        + ( ring_vertex + 1 ) % NB_RING_VERTICES,
                    true, true );
                builder.add_line_surface_boundary_relationship( line, cap );
                builder.add_line_surface_boundary_relationship( line, side );
            }
            cap_builder->create_polygon( { 0, 1, 2 } );
            cap_builder->compute_polygon_adjacencies();
            builder.add_surface_block_boundary_relationship( cap, block );
            builder.add_surface_in_model_boundary( cap, model_boundary );
        }
        return { block.id(), seam.id() };
    }

    void test_inactive_model_boundary_free_lines()
    {
        geode::BRep brep;
        TwoCubesBuilder cubes{ brep };
        const auto& block = cubes.merged_block( {} );
        const auto tip = cubes.corner( geode::Point3D{ { 1, 0.5, 0.5 } } );
        const auto& open_surface = cubes.surface( std::array{
            cubes.vertex( 1, 0, 0 ), tip, cubes.vertex( 1, 1, 0 ) } );
        geode::BRepBuilder builder{ brep };
        const auto& closed_boundary =
            brep.model_boundary( builder.add_model_boundary() );
        for( const auto& surface : brep.boundaries( block ) )
        {
            builder.add_surface_in_model_boundary( surface, closed_boundary );
        }
        const auto& open_boundary =
            brep.model_boundary( builder.add_model_boundary() );
        builder.add_surface_in_model_boundary( open_surface, open_boundary );
        const geode::BRepBlocksTopology blocks_topology{ brep };
        geode::OpenGeodeInspectorInspectionException::test(
            blocks_topology.model_boundaries_free_lines().size() == 2
                && !blocks_topology.model_boundaries_are_closed(),
            "[free lines] The two Lines ending inside the model of an active "
            "ModelBoundary should be free" );
        builder.set_model_boundary_active( open_boundary, false );
        geode::OpenGeodeInspectorInspectionException::test(
            blocks_topology.model_boundaries_free_lines().size() == 2
                && !blocks_topology.model_boundaries_are_closed(),
            "[free lines] Deactivating a ModelBoundary should not close the "
            "ModelBoundaries: they describe the whole model" );
    }

    void test_degenerate_line_edge()
    {
        // Two vertices of the triangle and both ends of the Line edge are
        // linked to the same unique vertex
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        builder.create_unique_vertices( 2 );
        const std::array< geode::Point3D, 3 > points{ geode::Point3D{
                                                          { 0, 0, 0 } },
            geode::Point3D{ { 0, 0, 0 } }, geode::Point3D{ { 1, 0, 0 } } };
        const auto& surface = brep.surface( builder.add_surface() );
        auto surface_builder = builder.surface_mesh_builder( surface );
        for( const auto vertex : geode::LRange{ 3 } )
        {
            surface_builder->create_point( points[vertex] );
            builder.set_unique_vertex(
                { surface.component_id(), vertex }, vertex / 2 );
        }
        surface_builder->create_polygon( { 0, 1, 2 } );
        surface_builder->compute_polygon_adjacencies();
        const auto& line = brep.line( builder.add_line() );
        auto line_builder = builder.line_mesh_builder( line );
        for( const auto vertex : geode::LRange{ 2 } )
        {
            line_builder->create_point( points[vertex] );
            builder.set_unique_vertex( { line.component_id(), vertex }, 0 );
        }
        line_builder->create_edge( 0, 1 );
        builder.add_line_surface_boundary_relationship( line, surface );
        const auto& block = brep.block( builder.add_block() );
        builder.add_surface_block_boundary_relationship( surface, block );
        builder.add_surface_in_model_boundary(
            surface, brep.model_boundary( builder.add_model_boundary() ) );
        check_boundary_free_lines( brep, block.id(), std::array{ line.id() },
            "Line edge on a single unique vertex" );
    }

    void test_line_edge_beyond_unique_vertices()
    {
        geode::BRep brep;
        const auto tube = build_tube( brep, { true, true, true } );
        // Corrupt the links: the seam vertices point to unique vertices
        // which do not exist
        const auto unique_vertices =
            brep.line( tube.seam )
                .mesh()
                .vertex_attribute_manager()
                .find_attribute< geode::VariableAttribute, geode::index_t >(
                    brep.unique_vertex_attribute_id() );
        unique_vertices->set_value( 0, brep.nb_unique_vertices() );
        unique_vertices->set_value( 1, brep.nb_unique_vertices() + 1 );
        check_boundary_free_lines( brep, tube.block, std::array{ tube.seam },
            "Line edge beyond the unique vertices" );
    }

    void test_seam_line()
    {
        geode::BRep closed;
        const auto closed_tube = build_tube( closed, { true, true, true } );
        check_boundary_free_lines( closed, closed_tube.block, {}, "seam Line" );

        geode::BRep unmeshed_side;
        const auto unmeshed_side_tube =
            build_tube( unmeshed_side, { false, true, true } );
        check_boundary_free_lines( unmeshed_side, unmeshed_side_tube.block,
            std::array{ unmeshed_side_tube.seam },
            "seam Line of a Surface without mesh" );

        geode::BRep seam_without_edge;
        const auto seam_without_edge_tube =
            build_tube( seam_without_edge, { true, false, true } );
        check_boundary_free_lines( seam_without_edge,
            seam_without_edge_tube.block,
            std::array{ seam_without_edge_tube.seam },
            "seam Line without edge" );

        geode::BRep unlinked_seam;
        const auto unlinked_seam_tube =
            build_tube( unlinked_seam, { true, true, false } );
        check_boundary_free_lines( unlinked_seam, unlinked_seam_tube.block,
            std::array{ unlinked_seam_tube.seam },
            "seam Line without unique vertex" );
    }

    const geode::Corner3D& add_corner_bounding_lines( const geode::BRep& brep,
        geode::BRepBuilder& builder,
        geode::index_t unique_vertex,
        absl::Span< const geode::uuid > lines )
    {
        const auto& corner = brep.corner( builder.add_corner() );
        builder.corner_mesh_builder( corner )->create_point(
            line_point( unique_vertex ) );
        builder.set_unique_vertex(
            { corner.component_id(), 0 }, unique_vertex );
        for( const auto& line : lines )
        {
            builder.add_corner_line_boundary_relationship(
                corner, brep.line( line ) );
        }
        return corner;
    }

    // A square Surface 0-1-2-3 of center 4 and a triangle Surface 4-5-6 have
    // only unique vertex 4 in common: its Corner is internal to the square and
    // boundary of the two Lines of the triangle, 4-5 and 5-6-4
    void test_corner_internal_to_touched_surface()
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        builder.create_unique_vertices( 7 );
        const auto& square = add_triangulated_surface( brep, builder,
            std::array< geode::index_t, 5 >{ 0, 1, 2, 3, 4 },
            std::array{ std::array< geode::index_t, 3 >{ 0, 1, 4 },
                std::array< geode::index_t, 3 >{ 1, 2, 4 },
                std::array< geode::index_t, 3 >{ 2, 3, 4 },
                std::array< geode::index_t, 3 >{ 3, 0, 4 } } );
        const auto& square_line = add_line_through(
            brep, builder, std::array< geode::index_t, 5 >{ 0, 1, 2, 3, 0 } );
        builder.add_line_surface_boundary_relationship( square_line, square );
        add_corner_bounding_lines(
            brep, builder, 0, std::array{ square_line.id() } );
        const auto& triangle = add_triangulated_surface( brep, builder,
            std::array< geode::index_t, 3 >{ 4, 5, 6 },
            std::array< std::array< geode::index_t, 3 >, 1 >{
                { { 0, 1, 2 } } } );
        const auto& short_line = add_line_through(
            brep, builder, std::array< geode::index_t, 2 >{ 4, 5 } );
        const auto& long_line = add_line_through(
            brep, builder, std::array< geode::index_t, 3 >{ 5, 6, 4 } );
        builder.add_line_surface_boundary_relationship( short_line, triangle );
        builder.add_line_surface_boundary_relationship( long_line, triangle );
        const std::array triangle_lines{ short_line.id(), long_line.id() };
        add_corner_bounding_lines( brep, builder, 5, triangle_lines );
        builder.add_corner_surface_internal_relationship(
            add_corner_bounding_lines( brep, builder, 4, triangle_lines ),
            square );

        const geode::BRepTopologyInspector inspector{ brep };
        const auto result = inspector.inspect_brep_topology();
        geode::OpenGeodeInspectorInspectionException::test(
            result.nb_issues() == 0,
            "[corner in touched surface] A Corner internal to a Surface and "
            "boundary of the Lines of another Surface should not be reported: ",
            result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.brep_topology_is_valid(),
            "[corner in touched surface] A BRep without topology issue should "
            "have a valid topology" );
    }

    void test_free_corner()
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        builder.create_unique_vertices( 1 );
        add_corner_bounding_lines( brep, builder, 0, {} );
        const geode::BRepCornersTopology inspector{ brep };
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.corner_is_not_internal_nor_boundary( 0 ).has_value()
                && !inspector.brep_corner_topology_is_valid( 0 ),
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
        test_line_embedded_in_block_message();
        test_free_line_message();
        test_multiply_embedded_line();
        test_multiply_embedded_surface();
        test_empty_model_boundary();
        test_checks_independent_of_failing_check();
        test_block_split_by_internal_surface();
        test_block_split_by_internal_surface_without_lines();
        test_open_boundaries();
        test_disjoint_closed_boundaries();
        test_surface_polygons_issues_are_counted();
        test_inactive_surface_has_no_issue();
        test_component_defects_make_topology_invalid();
        test_not_closed_model_boundaries_make_topology_invalid();
        test_components_without_mesh_keep_topology_valid();
        test_link_beyond_component_mesh();
        test_internal_line_ending_on_boundary_surface();
        test_internal_line_end_without_corner();
        test_corner_line_vertices_count();
        test_block_cmvs_on_line_of_inactive_surface();
        test_block_cmvs_on_line_of_inactive_internal_surfaces();
        test_block_cmvs_on_closed_line_at_corner();
        test_closed_line_touching_surface();
        test_closed_boundaries_free_lines();
        test_removed_surface_free_lines();
        test_two_removed_surfaces_free_lines();
        test_inactive_surface_free_lines();
        test_no_boundary_surface_free_lines();
        test_inactive_model_boundary_free_lines();
        test_degenerate_line_edge();
        test_line_edge_beyond_unique_vertices();
        test_seam_line();
        test_corner_internal_to_touched_surface();
        test_free_corner();
        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
