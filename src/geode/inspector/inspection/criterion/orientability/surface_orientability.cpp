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

#include <geode/inspector/inspection/criterion/orientability/surface_orientability.hpp>

#include <array>
#include <optional>
#include <queue>
#include <utility>

#include <absl/algorithm/container.h>
#include <absl/container/flat_hash_map.h>
#include <absl/container/flat_hash_set.h>
#include <absl/strings/str_cat.h>
#include <absl/strings/str_join.h>

#include <geode/basic/cancellation.hpp>
#include <geode/basic/pimpl_impl.hpp>

#include <geode/mesh/core/detail/vertex_cycle.hpp>
#include <geode/mesh/core/surface_mesh.hpp>

namespace
{
    using Edge = geode::detail::VertexCycle< std::array< geode::index_t, 2 > >;
    using Polygon = geode::detail::VertexCycle< geode::PolygonVertices >;

    [[nodiscard]] bool has_repeated_vertex( geode::PolygonVertices vertices )
    {
        absl::c_sort( vertices );
        return absl::c_adjacent_find( vertices ) != vertices.end();
    }

    template < geode::index_t dimension >
    class OrientationPropagator
    {
    public:
        explicit OrientationPropagator(
            const geode::SurfaceMesh< dimension >& mesh )
            : mesh_( mesh ),
              ignored_( mesh.nb_polygons(), false ),
              polygons_( mesh.nb_polygons() )
        {
            find_ignored_polygons();
            find_polygons_around_edges();
        }

        // One loop for each non orientable connected part
        [[nodiscard]] std::vector< std::vector< geode::index_t > >
            non_orientable_loops()
        {
            std::vector< std::vector< geode::index_t > > loops;
            for( const auto polygon : geode::Range{ mesh_.nb_polygons() } )
            {
                if( ignored_[polygon] || polygons_[polygon].visited )
                {
                    continue;
                }
                if( const auto connection = propagate_from( polygon ) )
                {
                    loops.emplace_back( loop( connection.value() ) );
                }
            }
            return loops;
        }

    private:
        struct EdgePolygons
        {
            std::array< geode::PolygonEdge, 2 > polygons;
            geode::index_t nb_polygons{ 0 };
        };

        struct VisitedPolygon
        {
            bool visited{ false };
            bool reversed{ false };
            geode::index_t depth{ 0 };
            geode::index_t previous{ geode::NO_ID };
        };

        void find_ignored_polygons()
        {
            absl::flat_hash_set< Polygon > unique_polygons;
            unique_polygons.reserve( mesh_.nb_polygons() );
            for( const auto polygon : geode::Range{ mesh_.nb_polygons() } )
            {
                geode::Cancellation::check();
                const auto vertices = mesh_.polygon_vertices( polygon );
                ignored_[polygon] =
                    has_repeated_vertex( vertices )
                    || !unique_polygons.emplace( vertices ).second;
            }
        }

        void find_polygons_around_edges()
        {
            for( const auto polygon : geode::Range{ mesh_.nb_polygons() } )
            {
                geode::Cancellation::check();
                if( ignored_[polygon] )
                {
                    continue;
                }
                for( const auto edge_id :
                    geode::LRange{ mesh_.nb_polygon_edges( polygon ) } )
                {
                    const geode::PolygonEdge polygon_edge{ polygon, edge_id };
                    auto& edge = edges_[Edge{
                        mesh_.polygon_edge_vertices( polygon_edge ) }];
                    if( edge.nb_polygons < 2 )
                    {
                        edge.polygons[edge.nb_polygons] = polygon_edge;
                    }
                    edge.nb_polygons++;
                }
            }
        }

        // Non manifold edges do not connect their polygons
        [[nodiscard]] std::optional< geode::PolygonEdge > adjacent_edge(
            const geode::PolygonEdge& polygon_edge ) const
        {
            const auto& edge = edges_.at(
                Edge{ mesh_.polygon_edge_vertices( polygon_edge ) } );
            if( edge.nb_polygons != 2 )
            {
                return std::nullopt;
            }
            return edge.polygons[0] == polygon_edge ? edge.polygons[1]
                                                    : edge.polygons[0];
        }

        // Visit the whole connected part, and return the first two connected
        // polygons whose orientations are not consistent
        [[nodiscard]] std::optional< std::array< geode::index_t, 2 > >
            propagate_from( geode::index_t first_polygon )
        {
            std::optional< std::array< geode::index_t, 2 > > inconsistent;
            std::queue< geode::index_t > queue;
            queue.push( first_polygon );
            polygons_[first_polygon].visited = true;
            while( !queue.empty() )
            {
                geode::Cancellation::check();
                const auto polygon = queue.front();
                queue.pop();
                for( const auto edge_id :
                    geode::LRange{ mesh_.nb_polygon_edges( polygon ) } )
                {
                    const geode::PolygonEdge edge{ polygon, edge_id };
                    const auto adjacent = adjacent_edge( edge );
                    if( !adjacent )
                    {
                        continue;
                    }
                    // Two polygons with the same orientation go through their
                    // common edge in opposite directions
                    const auto same_direction =
                        mesh_.polygon_edge_vertices( edge )[0]
                        == mesh_.polygon_edge_vertices( adjacent.value() )[0];
                    const auto reversed =
                        polygons_[polygon].reversed != same_direction;
                    auto& next = polygons_[adjacent->polygon_id];
                    if( !next.visited )
                    {
                        next = { true, reversed, polygons_[polygon].depth + 1,
                            polygon };
                        queue.push( adjacent->polygon_id );
                    }
                    else if( next.reversed != reversed && !inconsistent )
                    {
                        inconsistent = { polygon, adjacent->polygon_id };
                    }
                }
            }
            return inconsistent;
        }

        // Go back from both polygons to the first polygon they both come from
        [[nodiscard]] std::vector< geode::index_t > loop(
            const std::array< geode::index_t, 2 >& connection ) const
        {
            auto [polygon0, polygon1] = connection;
            std::vector< geode::index_t > side0{ polygon0 };
            std::vector< geode::index_t > side1;
            while( polygon0 != polygon1 )
            {
                if( polygons_[polygon0].depth >= polygons_[polygon1].depth )
                {
                    polygon0 = polygons_[polygon0].previous;
                    side0.push_back( polygon0 );
                }
                else
                {
                    side1.push_back( polygon1 );
                    polygon1 = polygons_[polygon1].previous;
                }
            }
            side0.insert( side0.end(), side1.rbegin(), side1.rend() );
            return side0;
        }

    private:
        const geode::SurfaceMesh< dimension >& mesh_;
        std::vector< bool > ignored_;
        std::vector< VisitedPolygon > polygons_;
        absl::flat_hash_map< Edge, EdgePolygons > edges_;
    };
} // namespace

namespace geode
{
    template < index_t dimension >
    class SurfaceMeshOrientability< dimension >::Impl
    {
    public:
        explicit Impl( const SurfaceMesh< dimension >& mesh ) : mesh_( mesh ) {}

        [[nodiscard]] InspectionIssues< std::vector< index_t > >
            non_orientable_loops() const
        {
            InspectionIssues< std::vector< index_t > > issues{
                "non orientable polygons"
            };
            OrientationPropagator< dimension > propagator{ mesh_ };
            for( auto& loop : propagator.non_orientable_loops() )
            {
                auto message =
                    absl::StrCat( "polygons ", absl::StrJoin( loop, ", " ),
                        " are connected like a Mobius strip." );
                issues.add_issue( std::move( loop ), std::move( message ) );
            }
            return issues;
        }

    private:
        const SurfaceMesh< dimension >& mesh_;
    };

    template < index_t dimension >
    SurfaceMeshOrientability< dimension >::SurfaceMeshOrientability(
        const SurfaceMesh< dimension >& mesh )
        : impl_( mesh )
    {
    }

    template < index_t dimension >
    SurfaceMeshOrientability< dimension >::~SurfaceMeshOrientability() =
        default;

    template < index_t dimension >
    bool SurfaceMeshOrientability< dimension >::mesh_is_orientable() const
    {
        return impl_->non_orientable_loops().nb_issues() == 0;
    }

    template < index_t dimension >
    InspectionIssues< std::vector< index_t > >
        SurfaceMeshOrientability< dimension >::non_orientable_loops() const
    {
        return impl_->non_orientable_loops();
    }

    template class opengeode_inspector_inspection_api
        SurfaceMeshOrientability< 2 >;
    template class opengeode_inspector_inspection_api
        SurfaceMeshOrientability< 3 >;
} // namespace geode
