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

#include <geode/inspector/inspection/criterion/manifold/brep_meshes_manifold.hpp>

#include <absl/algorithm/container.h>
#include <absl/container/flat_hash_map.h>
#include <absl/container/inlined_vector.h>

#include <async++.h>

#include <geode/basic/algorithm.hpp>
#include <geode/basic/cancellation.hpp>
#include <geode/basic/logger.hpp>
#include <geode/basic/pimpl_impl.hpp>
#include <geode/basic/progress_logger.hpp>

#include <geode/mesh/core/detail/vertex_cycle.hpp>
#include <geode/mesh/core/edged_curve.hpp>
#include <geode/mesh/core/solid_mesh.hpp>
#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/helpers/component_mesh_polygons.hpp>
#include <geode/model/mixin/core/block.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/core/brep.hpp>

#include <geode/inspector/inspection/criterion/internal/component_meshes_manifold.hpp>
#include <geode/inspector/inspection/criterion/manifold/solid_edge_manifold.hpp>
#include <geode/inspector/inspection/criterion/manifold/solid_facet_manifold.hpp>
#include <geode/inspector/inspection/criterion/manifold/solid_vertex_manifold.hpp>

#include <geode/inspector/inspection/internal/inspection_progress.hpp>

namespace geode
{
    index_t BRepMeshesManifoldInspectionResult::nb_issues() const
    {
        return meshes_non_manifold_vertices.nb_issues()
               + meshes_non_manifold_edges.nb_issues()
               + meshes_non_manifold_facets.nb_issues()
               + brep_non_manifold_edges.nb_issues()
               + brep_non_manifold_facets.nb_issues();
    }

    std::string BRepMeshesManifoldInspectionResult::string() const
    {
        std::string message;
        if( meshes_non_manifold_vertices.nb_issues() != 0 )
        {
            absl::StrAppend( &message, meshes_non_manifold_vertices.string() );
        }
        if( meshes_non_manifold_edges.nb_issues() != 0 )
        {
            absl::StrAppend( &message, meshes_non_manifold_edges.string() );
        }
        if( meshes_non_manifold_facets.nb_issues() != 0 )
        {
            absl::StrAppend( &message, meshes_non_manifold_facets.string() );
        }
        if( brep_non_manifold_edges.nb_issues() != 0 )
        {
            absl::StrAppend( &message, brep_non_manifold_edges.string() );
        }
        if( brep_non_manifold_facets.nb_issues() != 0 )
        {
            absl::StrAppend( &message, brep_non_manifold_facets.string() );
        }
        if( !message.empty() )
        {
            return message;
        }
        return "no manifold issues in model meshes \n";
    }

    std::string BRepMeshesManifoldInspectionResult::inspection_type() const
    {
        return "manifold inspection";
    }

    class BRepComponentMeshesManifold::Impl
        : public internal::ComponentMeshesManifold< BRep >
    {
    public:
        explicit Impl( const BRep& brep )
            : internal::ComponentMeshesManifold< BRep >( brep )
        {
        }

        void add_component_meshes_non_manifold_vertices(
            InspectionIssuesMap< index_t >& components_non_manifold_vertices )
            const
        {
            ComponentMeshesManifold< BRep >::
                add_surfaces_meshes_non_manifold_vertices(
                    components_non_manifold_vertices );
            for( const auto& block : model().active_blocks() )
            {
                const SolidMeshVertexManifold3D inspector{ block.mesh() };
                auto non_manifold_vertices = inspector.non_manifold_vertices();
                non_manifold_vertices.set_description( absl::StrCat( "Block ",
                    block.name().value_or( block.id().string() ), " (",
                    block.id().string(), ") non manifold vertices" ) );
                components_non_manifold_vertices.add_issues_to_map(
                    block.id(), std::move( non_manifold_vertices ) );
            }
        }

        void add_component_meshes_non_manifold_edges(
            InspectionIssuesMap< std::array< index_t, 2 > >&
                components_non_manifold_edges ) const
        {
            ComponentMeshesManifold< BRep >::
                add_surfaces_meshes_non_manifold_edges(
                    components_non_manifold_edges );
            for( const auto& block : model().active_blocks() )
            {
                const SolidMeshEdgeManifold3D inspector{ block.mesh() };
                auto non_manifold_edges = inspector.non_manifold_edges();
                non_manifold_edges.set_description( absl::StrCat( "Block ",
                    block.name().value_or( block.id().string() ), " (",
                    block.id().string(), ") non manifold edges" ) );
                components_non_manifold_edges.add_issues_to_map(
                    block.id(), std::move( non_manifold_edges ) );
            }
        }

        void add_component_meshes_non_manifold_facets(
            InspectionIssuesMap< PolyhedronFacetVertices >&
                components_non_manifold_facets ) const
        {
            for( const auto& block : model().active_blocks() )
            {
                const SolidMeshFacetManifold3D inspector{ block.mesh() };
                auto non_manifold_facets = inspector.non_manifold_facets();
                non_manifold_facets.set_description( absl::StrCat( "Block ",
                    block.name().value_or( block.id().string() ), " (",
                    block.id().string(), ") non manifold facets" ) );
                components_non_manifold_facets.add_issues_to_map(
                    block.id(), std::move( non_manifold_facets ) );
            }
        }

        void add_model_non_manifold_edges(
            InspectionIssues< BRepNonManifoldEdge >& issues ) const
        {
            using Edge = detail::VertexCycle< std::array< index_t, 2 > >;
            struct EdgeSurfaces
            {
                index_t first_occurrence{ 0 };
                absl::InlinedVector< uuid, 2 > surfaces{};
            };
            absl::flat_hash_map< Edge, EdgeSurfaces > edges_map;
            index_t occurrence{ 0 };
            for( const auto& surface : model().active_surfaces() )
            {
                const auto& mesh = surface.mesh();
                std::vector< index_t > unique_vertices( mesh.nb_vertices() );
                for( const auto v : Indices{ unique_vertices } )
                {
                    unique_vertices[v] =
                        model().unique_vertex( { surface.component_id(), v } );
                }
                for( const auto polygon_id : Range{ mesh.nb_polygons() } )
                {
                    Cancellation::check();
                    for( const auto edge_id :
                        LRange{ mesh.nb_polygon_edges( polygon_id ) } )
                    {
                        const auto adj =
                            mesh.polygon_adjacent( { polygon_id, edge_id } );
                        if( !adj || adj.value() < polygon_id )
                        {
                            continue;
                        }
                        const auto edge_vertices = mesh.polygon_edge_vertices(
                            { polygon_id, edge_id } );
                        const auto vertex0 = unique_vertices[edge_vertices[0]];
                        const auto vertex1 = unique_vertices[edge_vertices[1]];
                        // Unlinked vertices are reported by the topology
                        // inspection, they cannot be compared here
                        if( vertex0 == NO_ID || vertex1 == NO_ID )
                        {
                            continue;
                        }
                        auto [it, inserted] = edges_map.try_emplace(
                            Edge{ std::array{ vertex0, vertex1 } } );
                        if( inserted )
                        {
                            it->second.first_occurrence = occurrence;
                        }
                        // One Surface alone is checked by the Surface edges
                        // inspection
                        if( !absl::c_linear_search(
                                it->second.surfaces, surface.id() ) )
                        {
                            it->second.surfaces.push_back( surface.id() );
                        }
                        occurrence++;
                    }
                }
            }
            std::vector< std::pair< Edge, EdgeSurfaces > > edges;
            for( auto& edge : edges_map )
            {
                if( edge.second.surfaces.size() > 1 )
                {
                    edges.emplace_back( edge.first, std::move( edge.second ) );
                }
            }
            absl::c_sort( edges, []( const auto& lhs, const auto& rhs ) {
                return lhs.second.first_occurrence
                       < rhs.second.first_occurrence;
            } );
            for( auto& edge : edges )
            {
                std::string message = absl::StrCat(
                    "Model edge between unique vertices ",
                    edge.first.vertices()[0], " and ", edge.first.vertices()[1],
                    " is not manifold: it is on several Surfaces: " );
                for( const auto& surface_uuid : edge.second.surfaces )
                {
                    absl::StrAppend( &message,
                        model()
                            .surface( surface_uuid )
                            .name()
                            .value_or( surface_uuid.string() ),
                        " (", surface_uuid.string(), "), " );
                }
                absl::StrAppend( &message, "but not on their border" );
                issues.add_issue( BRepNonManifoldEdge{ edge.first.vertices(),
                                      { edge.second.surfaces.begin(),
                                          edge.second.surfaces.end() } },
                    message );
            }
            for( const auto& line : model().active_lines() )
            {
                const auto& mesh = line.mesh();
                if( mesh.nb_edges() != 1
                    || model().nb_embedding_surfaces( line ) == 0 )
                {
                    continue;
                }
                std::array< index_t, 2 > edge_unique_vertices{ NO_ID, NO_ID };
                for( const auto edge_vertex : LRange{ 2 } )
                {
                    edge_unique_vertices[edge_vertex] =
                        model().unique_vertex( { line.component_id(),
                            mesh.edge_vertex( { 0, edge_vertex } ) } );
                }
                if( several_cmvs_on_one_vertex( edge_unique_vertices ) )
                {
                    continue;
                }
                std::string message = absl::StrCat(
                    "Model edge between unique vertices ",
                    edge_unique_vertices[0], " and ", edge_unique_vertices[1],
                    " is not manifold: it belongs to internal Line ",
                    line.name().value_or( line.id().string() ), " (",
                    line.id().string(), ") with only one edge" );
                issues.add_issue(
                    BRepNonManifoldEdge{ edge_unique_vertices, { line.id() } },
                    message );
            }
        }

        void add_model_non_manifold_facets(
            InspectionIssues< BRepNonManifoldFacet >& issues ) const
        {
            for( const auto& surface : model().active_surfaces() )
            {
                const auto& mesh = surface.mesh();
                if( mesh.nb_polygons() != 1
                    || model().nb_embedding_blocks( surface ) == 0 )
                {
                    continue;
                }
                auto facet_vertices =
                    polygon_unique_vertices( model(), surface, 0 );
                if( several_cmvs_on_one_vertex( facet_vertices ) )
                {
                    continue;
                }
                std::string message = "Model facet between unique vertices ";
                for( const auto polygon_vertex : facet_vertices )
                {
                    absl::StrAppend( &message, polygon_vertex, " " );
                }
                absl::StrAppend( &message,
                    " is not manifold: it belongs to internal Surface ",
                    surface.name().value_or( surface.id().string() ), " (",
                    surface.id().string(), ") with only one facet" );
                issues.add_issue(
                    BRepNonManifoldFacet{ facet_vertices, { surface.id() } },
                    message );
            }
        }

    private:
        [[nodiscard]] bool several_cmvs_on_one_vertex(
            absl::Span< const index_t > unique_vertices ) const
        {
            for( const auto unique_vertex : unique_vertices )
            {
                // Unlinked vertices are reported by the topology inspection
                if( unique_vertex == NO_ID
                    || model().component_mesh_vertices( unique_vertex ).size()
                           > 1 )
                {
                    return true;
                }
            }
            return false;
        }
    };

    BRepComponentMeshesManifold::BRepComponentMeshesManifold(
        const BRep& model )
        : impl_{ model }
    {
    }

    BRepComponentMeshesManifold::~BRepComponentMeshesManifold() = default;

    BRepMeshesManifoldInspectionResult
        BRepComponentMeshesManifold::inspect_brep_manifold() const
    {
        BRepMeshesManifoldInspectionResult result;
        ProgressLogger progress{ Logger::LEVEL::debug,
            "Inspecting BRep meshes manifold", 5 };
        async::parallel_invoke(
            internal::inspection_task( progress, "Meshes non manifold vertices",
                [this, &result] {
                    impl_->add_component_meshes_non_manifold_vertices(
                        result.meshes_non_manifold_vertices );
                } ),
            internal::inspection_task( progress, "Meshes non manifold edges",
                [this, &result] {
                    impl_->add_component_meshes_non_manifold_edges(
                        result.meshes_non_manifold_edges );
                } ),
            internal::inspection_task( progress, "Meshes non manifold facets",
                [this, &result] {
                    impl_->add_component_meshes_non_manifold_facets(
                        result.meshes_non_manifold_facets );
                } ),
            internal::inspection_task( progress, "BRep non manifold edges",
                [this, &result] {
                    impl_->add_model_non_manifold_edges(
                        result.brep_non_manifold_edges );
                } ),
            internal::inspection_task(
                progress, "BRep non manifold facets", [this, &result] {
                    impl_->add_model_non_manifold_facets(
                        result.brep_non_manifold_facets );
                } ) );
        return result;
    }
} // namespace geode
