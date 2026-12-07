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

#include <geode/basic/assert.hpp>
#include <geode/basic/logger.hpp>

#include <geode/geometry/point.hpp>

#include <geode/mesh/builder/edged_curve_builder.hpp>
#include <geode/mesh/builder/solid_mesh_builder.hpp>
#include <geode/mesh/builder/surface_mesh_builder.hpp>
#include <geode/mesh/core/edged_curve.hpp>
#include <geode/mesh/core/solid_mesh.hpp>
#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/mixin/core/block.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/builder/brep_builder.hpp>
#include <geode/model/representation/core/brep.hpp>

#include <geode/inspector/inspection/criterion/adjacency/brep_meshes_adjacency.hpp>
#include <geode/inspector/inspection/criterion/manifold/brep_meshes_manifold.hpp>

namespace
{
    // Two triangles sharing an edge, vertices not linked to unique vertices
    const geode::Surface3D& add_square_surface(
        const geode::BRep& brep, geode::BRepBuilder& builder, double z )
    {
        const auto& surface = brep.surface( builder.add_surface() );
        auto mesh_builder = builder.surface_mesh_builder( surface );
        mesh_builder->create_point( geode::Point3D{ { 0, 0, z } } );
        mesh_builder->create_point( geode::Point3D{ { 1, 0, z } } );
        mesh_builder->create_point( geode::Point3D{ { 0, 1, z } } );
        mesh_builder->create_point( geode::Point3D{ { 1, 1, z } } );
        mesh_builder->create_polygon( { 0, 1, 2 } );
        mesh_builder->create_polygon( { 1, 3, 2 } );
        mesh_builder->compute_polygon_adjacencies();
        return surface;
    }

    // One triangle per apex, all on the edge [(0,0,0), (1,0,0)].
    // With cut_mesh, each triangle has its own copies of the edge vertices,
    // otherwise they share them. Edge vertices are linked to unique vertices
    // 0 and 1, apexes to the next ones.
    const geode::Surface3D& add_fan_surface( const geode::BRep& brep,
        geode::BRepBuilder& builder,
        absl::Span< const geode::Point3D > apexes,
        bool cut_mesh )
    {
        const auto& surface = brep.surface( builder.add_surface() );
        auto mesh_builder = builder.surface_mesh_builder( surface );
        const auto nb_unique_vertices = brep.nb_unique_vertices();
        builder.create_unique_vertices( 2 + apexes.size() );
        const auto add_edge_vertices = [&] {
            const auto v0 =
                mesh_builder->create_point( geode::Point3D{ { 0, 0, 0 } } );
            const auto v1 =
                mesh_builder->create_point( geode::Point3D{ { 1, 0, 0 } } );
            builder.set_unique_vertex(
                { surface.component_id(), v0 }, nb_unique_vertices );
            builder.set_unique_vertex(
                { surface.component_id(), v1 }, nb_unique_vertices + 1 );
            return std::array< geode::index_t, 2 >{ v0, v1 };
        };
        auto edge_vertices = add_edge_vertices();
        for( const auto apex : geode::Indices{ apexes } )
        {
            if( cut_mesh && apex != 0 )
            {
                edge_vertices = add_edge_vertices();
            }
            const auto apex_vertex = mesh_builder->create_point( apexes[apex] );
            builder.set_unique_vertex( { surface.component_id(), apex_vertex },
                nb_unique_vertices + 2 + apex );
            mesh_builder->create_polygon(
                { edge_vertices[0], edge_vertices[1], apex_vertex } );
        }
        mesh_builder->compute_polygon_adjacencies();
        return surface;
    }

    geode::index_t nb_surface_non_manifold_edges(
        const geode::BRepMeshesManifoldInspectionResult& result,
        const geode::Surface3D& surface )
    {
        const auto& issues_map = result.meshes_non_manifold_edges.issues_map();
        if( !issues_map.contains( surface.id() ) )
        {
            return 0;
        }
        return issues_map.at( surface.id() ).nb_issues();
    }

    const std::array< geode::Point3D, 4 > fan_apexes{
        geode::Point3D{ { 0.5, 1, 0 } }, geode::Point3D{ { 0.5, -1, 0 } },
        geode::Point3D{ { 0.5, 0, 1 } }, geode::Point3D{ { 0.5, 0, -1 } }
    };
} // namespace

void check_model_edges_without_unique_vertices()
{
    geode::BRep brep;
    geode::BRepBuilder builder{ brep };
    add_square_surface( brep, builder, 0 );
    add_square_surface( brep, builder, 1 );
    const geode::BRepComponentMeshesManifold inspector{ brep };
    const auto result = inspector.inspect_brep_manifold();
    geode::OpenGeodeInspectorInspectionException::test(
        result.brep_non_manifold_edges.nb_issues() == 0,
        "[Test] Edges without unique vertices should not be seen as shared "
        "by several surfaces: ",
        result.brep_non_manifold_edges.string() );
}

void check_single_edge_line_without_unique_vertices()
{
    geode::BRep brep;
    geode::BRepBuilder builder{ brep };
    const auto& surface = add_square_surface( brep, builder, 0 );
    const auto& line = brep.line( builder.add_line() );
    auto mesh_builder = builder.line_mesh_builder( line );
    mesh_builder->create_point( geode::Point3D{ { 0, 0, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 1, 1, 0 } } );
    mesh_builder->create_edge( 0, 1 );
    builder.add_line_surface_internal_relationship( line, surface );
    builder.create_unique_vertices( 1 );
    const geode::BRepComponentMeshesManifold inspector{ brep };
    const auto result = inspector.inspect_brep_manifold();
    geode::OpenGeodeInspectorInspectionException::test(
        result.brep_non_manifold_edges.nb_issues() == 0,
        "[Test] Single edge line without unique vertices should not be "
        "checked: ",
        result.brep_non_manifold_edges.string() );
}

void check_block_facets_without_unique_vertices()
{
    geode::BRep brep;
    geode::BRepBuilder builder{ brep };
    const auto& block = brep.block( builder.add_block() );
    auto mesh_builder = builder.block_mesh_builder( block );
    mesh_builder->create_point( geode::Point3D{ { 0, 0, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 1, 0, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 0, 1, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 0, 0, 1 } } );
    mesh_builder->create_polyhedron( { 0, 1, 2, 3 },
        { { 1, 3, 2 }, { 0, 2, 3 }, { 3, 1, 0 }, { 0, 1, 2 } } );
    const geode::BRepComponentMeshesAdjacency inspector{ brep };
    const auto result = inspector.inspect_brep_meshes_adjacencies();
    const auto& issues_map =
        result.blocks_facets_with_wrong_adjacencies.issues_map();
    geode::OpenGeodeInspectorInspectionException::test(
        issues_map.contains( block.id() )
            && issues_map.at( block.id() ).nb_issues() == 4,
        "[Test] Block border facets without unique vertices should be "
        "reported as not on a Surface" );
}

void check_cut_surface_non_manifold_edge()
{
    for( const geode::index_t nb_polygons : { 3, 4 } )
    {
        geode::BRep brep;
        geode::BRepBuilder builder{ brep };
        const auto& surface = add_fan_surface( brep, builder,
            absl::MakeConstSpan( fan_apexes ).first( nb_polygons ), true );
        const geode::BRepComponentMeshesManifold inspector{ brep };
        const auto result = inspector.inspect_brep_manifold();
        geode::OpenGeodeInspectorInspectionException::test(
            nb_surface_non_manifold_edges( result, surface ) == 1
                && result.meshes_non_manifold_edges.nb_issues() == 1,
            "[Test] ", nb_polygons,
            " polygons of one Surface on one edge, each with its own copies "
            "of the edge vertices, should give one non manifold edge: ",
            result.string() );
        geode::OpenGeodeInspectorInspectionException::test(
            result.nb_issues() == 1,
            "[Test] Cut Surface non manifold edge should be reported once: ",
            result.string() );
    }
}

void check_partially_cut_surface_non_manifold_edge()
{
    geode::BRep brep;
    geode::BRepBuilder builder{ brep };
    const auto& surface = brep.surface( builder.add_surface() );
    auto mesh_builder = builder.surface_mesh_builder( surface );
    // Triangles 0 and 1 share the edge vertices, triangle 2 has copies
    mesh_builder->create_point( geode::Point3D{ { 0, 0, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 1, 0, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 0.5, 1, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 0.5, -1, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 0, 0, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 1, 0, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 0.5, 0, 1 } } );
    mesh_builder->create_polygon( { 0, 1, 2 } );
    mesh_builder->create_polygon( { 1, 0, 3 } );
    mesh_builder->create_polygon( { 4, 5, 6 } );
    mesh_builder->compute_polygon_adjacencies();
    builder.create_unique_vertices( 5 );
    for( const auto v : geode::Range{ 7 } )
    {
        const std::array< geode::index_t, 7 > unique_vertices{ 0, 1, 2, 3, 0, 1,
            4 };
        builder.set_unique_vertex(
            { surface.component_id(), v }, unique_vertices[v] );
    }
    const geode::BRepComponentMeshesManifold inspector{ brep };
    const auto result = inspector.inspect_brep_manifold();
    geode::OpenGeodeInspectorInspectionException::test(
        nb_surface_non_manifold_edges( result, surface ) == 1
            && result.nb_issues() == 1,
        "[Test] Partially cut Surface non manifold edge should be reported "
        "once: ",
        result.string() );
}

void check_uncut_surface_non_manifold_edge_reported_once()
{
    geode::BRep brep;
    geode::BRepBuilder builder{ brep };
    const auto& surface = add_fan_surface(
        brep, builder, absl::MakeConstSpan( fan_apexes ).first( 3 ), false );
    const geode::BRepComponentMeshesManifold inspector{ brep };
    const auto result = inspector.inspect_brep_manifold();
    geode::OpenGeodeInspectorInspectionException::test(
        nb_surface_non_manifold_edges( result, surface ) == 1
            && result.meshes_non_manifold_edges.nb_issues() == 1,
        "[Test] Non manifold edge of the Surface mesh should be reported "
        "once: ",
        result.string() );
}

void check_cut_surface_manifold_edge()
{
    geode::BRep brep;
    geode::BRepBuilder builder{ brep };
    const auto& surface = add_fan_surface(
        brep, builder, absl::MakeConstSpan( fan_apexes ).first( 2 ), true );
    const auto& line = brep.line( builder.add_line() );
    auto mesh_builder = builder.line_mesh_builder( line );
    mesh_builder->create_point( geode::Point3D{ { 0, 0, 0 } } );
    mesh_builder->create_point( geode::Point3D{ { 1, 0, 0 } } );
    mesh_builder->create_edge( 0, 1 );
    builder.add_line_surface_internal_relationship( line, surface );
    builder.set_unique_vertex( { line.component_id(), 0 }, 0 );
    builder.set_unique_vertex( { line.component_id(), 1 }, 1 );
    const geode::BRepComponentMeshesManifold inspector{ brep };
    const auto result = inspector.inspect_brep_manifold();
    geode::OpenGeodeInspectorInspectionException::test( result.nb_issues() == 0,
        "[Test] Surface cut along an internal Line with one polygon on each "
        "side should be manifold: ",
        result.string() );
}

void check_cut_surface_adjacent_pairs_non_manifold_edge()
{
    geode::BRep brep;
    geode::BRepBuilder builder{ brep };
    const auto& surface = brep.surface( builder.add_surface() );
    auto mesh_builder = builder.surface_mesh_builder( surface );
    // Two pairs of adjacent triangles on the edge, each pair with its own
    // copies of the edge vertices
    for( const auto z : { 1., -1. } )
    {
        mesh_builder->create_point( geode::Point3D{ { 0, 0, 0 } } );
        mesh_builder->create_point( geode::Point3D{ { 1, 0, 0 } } );
        mesh_builder->create_point( geode::Point3D{ { 0.5, 1, z } } );
        mesh_builder->create_point( geode::Point3D{ { 0.5, -1, z } } );
    }
    for( const geode::index_t first : { 0, 4 } )
    {
        mesh_builder->create_polygon( { first, first + 1, first + 2 } );
        mesh_builder->create_polygon( { first + 1, first, first + 3 } );
    }
    mesh_builder->compute_polygon_adjacencies();
    builder.create_unique_vertices( 6 );
    const std::array< geode::index_t, 8 > unique_vertices{ 0, 1, 2, 3, 0, 1, 4,
        5 };
    for( const auto v : geode::Indices{ unique_vertices } )
    {
        builder.set_unique_vertex(
            { surface.component_id(), v }, unique_vertices[v] );
    }
    const geode::BRepComponentMeshesManifold inspector{ brep };
    const auto result = inspector.inspect_brep_manifold();
    geode::OpenGeodeInspectorInspectionException::test(
        nb_surface_non_manifold_edges( result, surface ) == 1
            && result.brep_non_manifold_edges.nb_issues() == 0
            && result.nb_issues() == 1,
        "[Test] Two adjacent pairs of polygons of one Surface on one cut "
        "edge should be reported once, as a non manifold edge of the "
        "Surface: ",
        result.string() );
}

int main()
{
    try
    {
        geode::OpenGeodeInspectorInspectionLibrary::initialize();
        check_model_edges_without_unique_vertices();
        check_single_edge_line_without_unique_vertices();
        check_block_facets_without_unique_vertices();
        check_cut_surface_non_manifold_edge();
        check_partially_cut_surface_non_manifold_edge();
        check_cut_surface_adjacent_pairs_non_manifold_edge();
        check_uncut_surface_non_manifold_edge_reported_once();
        check_cut_surface_manifold_edge();

        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
