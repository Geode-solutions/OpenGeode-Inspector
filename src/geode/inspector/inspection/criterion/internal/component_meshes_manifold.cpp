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

#include <geode/inspector/inspection/criterion/internal/component_meshes_manifold.hpp>

#include <absl/container/flat_hash_map.h>
#include <absl/container/flat_hash_set.h>

#include <geode/basic/cancellation.hpp>
#include <geode/basic/logger.hpp>

#include <geode/mesh/core/detail/vertex_cycle.hpp>
#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/core/brep.hpp>
#include <geode/model/representation/core/section.hpp>

#include <geode/inspector/inspection/criterion/manifold/surface_edge_manifold.hpp>
#include <geode/inspector/inspection/criterion/manifold/surface_vertex_manifold.hpp>

namespace
{
    using Edge = geode::detail::VertexCycle< std::array< geode::index_t, 2 > >;

    // A Surface mesh cut along an edge (each polygon with its own copies of
    // the edge vertices) hides from the mesh check the polygons around this
    // edge: they are counted on the unique vertices
    template < typename Model >
    void add_non_manifold_unique_vertices_edges( const Model& model,
        const geode::Surface< Model::dim >& surface,
        geode::InspectionIssues< std::array< geode::index_t, 2 > >& issues )
    {
        const auto& mesh = surface.mesh();
        std::vector< geode::index_t > unique_vertices( mesh.nb_vertices() );
        for( const auto v : geode::Indices{ unique_vertices } )
        {
            unique_vertices[v] =
                model.unique_vertex( { surface.component_id(), v } );
        }
        const auto unique_edge =
            [&unique_vertices]( const std::array< geode::index_t, 2 >& edge )
            -> std::optional< Edge > {
            const auto vertex0 = unique_vertices[edge[0]];
            const auto vertex1 = unique_vertices[edge[1]];
            // Unlinked vertices are reported by the topology inspection, they
            // cannot be compared here
            if( vertex0 == geode::NO_ID || vertex1 == geode::NO_ID
                || vertex0 == vertex1 )
            {
                return std::nullopt;
            }
            return Edge{ std::array{ vertex0, vertex1 } };
        };
        absl::flat_hash_set< Edge > reported_edges;
        for( const auto& edge : issues.issues() )
        {
            if( const auto reported = unique_edge( edge ) )
            {
                reported_edges.insert( reported.value() );
            }
        }
        absl::flat_hash_map< Edge, geode::index_t > nb_polygon_edges;
        for( const auto polygon_id : geode::Range{ mesh.nb_polygons() } )
        {
            geode::Cancellation::check();
            for( const auto edge_id :
                geode::LRange{ mesh.nb_polygon_edges( polygon_id ) } )
            {
                if( const auto edge = unique_edge( mesh.polygon_edge_vertices(
                        { polygon_id, edge_id } ) ) )
                {
                    nb_polygon_edges[edge.value()]++;
                }
            }
        }
        // Second pass in polygon order for a deterministic issue order
        for( const auto polygon_id : geode::Range{ mesh.nb_polygons() } )
        {
            geode::Cancellation::check();
            for( const auto edge_id :
                geode::LRange{ mesh.nb_polygon_edges( polygon_id ) } )
            {
                const auto edge_vertices =
                    mesh.polygon_edge_vertices( { polygon_id, edge_id } );
                const auto edge = unique_edge( edge_vertices );
                if( !edge )
                {
                    continue;
                }
                const auto nb_edges = nb_polygon_edges.at( edge.value() );
                if( nb_edges <= 2
                    || !reported_edges.insert( edge.value() ).second )
                {
                    continue;
                }
                issues.add_issue( edge_vertices,
                    absl::StrCat( "edge between vertices ", edge_vertices[0],
                        " and ", edge_vertices[1], " (unique vertices ",
                        edge->vertices()[0], " and ", edge->vertices()[1],
                        ") is not manifold: ", nb_edges,
                        " polygon edges are on it, on several copies of its "
                        "vertices." ) );
            }
        }
    }
} // namespace

namespace geode
{
    namespace internal
    {
        template < typename Model >
        ComponentMeshesManifold< Model >::ComponentMeshesManifold(
            const Model& model )
            : model_( model )
        {
        }

        template < typename Model >
        void ComponentMeshesManifold< Model >::
            add_surfaces_meshes_non_manifold_vertices(
                InspectionIssuesMap< index_t >& surfaces_non_manifold_vertices )
                const
        {
            for( const auto& surface : model_.active_surfaces() )
            {
                const SurfaceMeshVertexManifold< Model::dim > inspector{
                    surface.mesh()
                };
                auto issues = inspector.non_manifold_vertices();
                issues.set_description( absl::StrCat( "Surface ",
                    surface.name().value_or( surface.id().string() ), " (",
                    surface.id().string(), ") non manifold vertices" ) );
                surfaces_non_manifold_vertices.add_issues_to_map(
                    surface.id(), std::move( issues ) );
            }
        }

        template < typename Model >

        void ComponentMeshesManifold< Model >::
            add_surfaces_meshes_non_manifold_edges(
                InspectionIssuesMap< std::array< index_t, 2 > >&
                    surfaces_non_manifold_edges ) const
        {
            for( const auto& surface : model_.active_surfaces() )
            {
                const SurfaceMeshEdgeManifold< Model::dim > inspector{
                    surface.mesh()
                };
                auto issues = inspector.non_manifold_edges();
                add_non_manifold_unique_vertices_edges(
                    model_, surface, issues );
                issues.set_description( absl::StrCat( "Surface ",
                    surface.name().value_or( surface.id().string() ), " (",
                    surface.id().string(), ") non manifold edges" ) );
                surfaces_non_manifold_edges.add_issues_to_map(
                    surface.id(), std::move( issues ) );
            }
        }

        template < typename Model >
        const Model& ComponentMeshesManifold< Model >::model() const
        {
            return model_;
        }

        template class opengeode_inspector_inspection_api
            ComponentMeshesManifold< Section >;
        template class opengeode_inspector_inspection_api
            ComponentMeshesManifold< BRep >;
    } // namespace internal
} // namespace geode
