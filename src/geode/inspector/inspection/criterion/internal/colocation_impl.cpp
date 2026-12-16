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

#include <geode/inspector/inspection/criterion/internal/colocation_impl.hpp>

#include <atomic>

#include <async++.h>

#include <geode/basic/cancellation.hpp>
#include <geode/basic/logger.hpp>

#include <geode/mesh/core/edged_curve.hpp>
#include <geode/mesh/core/point_set.hpp>
#include <geode/mesh/core/solid_mesh.hpp>
#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/geometry/distance.hpp>
#include <geode/geometry/point.hpp>

namespace
{
    // NNSearch only exists in 2D and 3D: the points of a 1D mesh are searched
    // in 2D, with a null second coordinate, which leaves distances unchanged.
    template < geode::index_t dimension >
    constexpr geode::index_t search_dimension = dimension == 1 ? 2 : dimension;

    template < geode::index_t dimension, typename Mesh >
    geode::NNSearch< search_dimension< dimension > > mesh_points_search(
        const Mesh& mesh )
    {
        constexpr auto search_dim = search_dimension< dimension >;
        std::vector< geode::Point< search_dim > > mesh_points(
            mesh.nb_vertices() );
        for( const auto point_index : geode::Range{ mesh.nb_vertices() } )
        {
            const auto& point = mesh.point( point_index );
            for( const auto coord : geode::LRange{ dimension } )
            {
                mesh_points[point_index].set_value(
                    coord, point.value( coord ) );
            }
        }
        return geode::NNSearch< search_dim >{ std::move( mesh_points ) };
    }

    template < geode::index_t dimension, typename Mesh >
    typename geode::NNSearch< search_dimension< dimension > >::ColocatedInfo
        mesh_points_colocated_info(
            const Mesh& mesh, double colocation_distance )
    {
        return mesh_points_search< dimension >( mesh ).colocated_index_mapping(
            colocation_distance );
    }

    template < geode::index_t dimension, typename Mesh >
    geode::InspectionIssues< std::vector< geode::index_t > >
        colocated_points_groups( const Mesh& mesh, double colocation_distance )
    {
        const auto mesh_colocation_info =
            mesh_points_colocated_info< dimension, Mesh >(
                mesh, colocation_distance );
        // Groups are only built for unique points having several input
        // points, ordered by unique point
        const auto& mapping = mesh_colocation_info.colocated_mapping;
        std::vector< geode::index_t > nb_points_per_unique(
            mesh_colocation_info.nb_unique_points(), 0 );
        for( const auto unique_point : mapping )
        {
            nb_points_per_unique[unique_point]++;
        }
        std::vector< geode::index_t > group_of_unique(
            nb_points_per_unique.size(), geode::NO_ID );
        geode::index_t nb_groups{ 0 };
        for( const auto unique_point : geode::Indices{ nb_points_per_unique } )
        {
            if( nb_points_per_unique[unique_point] > 1 )
            {
                group_of_unique[unique_point] = nb_groups++;
            }
        }
        std::vector< std::vector< geode::index_t > > colocated_points_indices(
            nb_groups );
        for( const auto point_index : geode::Indices{ mapping } )
        {
            const auto group = group_of_unique[mapping[point_index]];
            if( group != geode::NO_ID )
            {
                colocated_points_indices[group].push_back( point_index );
            }
        }

        geode::InspectionIssues< std::vector< geode::index_t > >
            groups_of_colocated_points{ "groups of colocated points" };
        for( const auto& colocated_points_group : colocated_points_indices )
        {
            const auto& unique_point =
                mesh_colocation_info.unique_points[mesh_colocation_info
                        .colocated_mapping[colocated_points_group[0]]];
            const auto position =
                dimension == 1
                    ? mesh.point( colocated_points_group[0] ).string()
                    : unique_point.string();
            std::string point_group_string;
            for( const auto point_index : colocated_points_group )
            {
                absl::StrAppend( &point_group_string, " ", point_index );
            }
            groups_of_colocated_points.add_issue( colocated_points_group,
                absl::StrCat( "vertices", point_group_string,
                    " are colocated at the position [", position, "]" ) );
        }
        return groups_of_colocated_points;
    }
} // namespace

namespace geode
{
    namespace internal
    {
        template < index_t dimension, typename Mesh >
        ColocationImpl< dimension, Mesh >::ColocationImpl( const Mesh& mesh )
            : mesh_( mesh )
        {
        }

        template < index_t dimension, typename Mesh >
        bool
            ColocationImpl< dimension, Mesh >::mesh_has_colocated_points() const
        {
            const auto nnsearch = mesh_points_search< dimension >( mesh_ );
            std::atomic< bool > has_colocated_points{ false };
            async::parallel_for(
                async::irange( index_t{ 0 }, nnsearch.nb_points() ),
                [&nnsearch, &has_colocated_points]( index_t point_index ) {
                    Cancellation::check();
                    if( has_colocated_points )
                    {
                        return;
                    }
                    const auto& point = nnsearch.point( point_index );
                    for( const auto neighbor : nnsearch.neighbors( point, 2 ) )
                    {
                        if( neighbor != point_index
                            && point_point_distance(
                                   point, nnsearch.point( neighbor ) )
                                   <= GLOBAL_EPSILON )
                        {
                            has_colocated_points = true;
                            return;
                        }
                    }
                } );
            return has_colocated_points;
        }

        template < index_t dimension, typename Mesh >
        InspectionIssues< std::vector< index_t > >
            ColocationImpl< dimension, Mesh >::colocated_points_groups() const
        {
            const auto colocated_points_indices =
                ::colocated_points_groups< dimension, Mesh >(
                    mesh_, GLOBAL_EPSILON );
            return colocated_points_indices;
        }

        template class opengeode_inspector_inspection_api
            ColocationImpl< 1, PointSet1D >;
        template class opengeode_inspector_inspection_api
            ColocationImpl< 2, PointSet2D >;
        template class opengeode_inspector_inspection_api
            ColocationImpl< 3, PointSet3D >;
        template class opengeode_inspector_inspection_api
            ColocationImpl< 1, EdgedCurve1D >;
        template class opengeode_inspector_inspection_api
            ColocationImpl< 2, EdgedCurve2D >;
        template class opengeode_inspector_inspection_api
            ColocationImpl< 3, EdgedCurve3D >;
        template class opengeode_inspector_inspection_api
            ColocationImpl< 2, SurfaceMesh2D >;
        template class opengeode_inspector_inspection_api
            ColocationImpl< 3, SurfaceMesh3D >;
        template class opengeode_inspector_inspection_api
            ColocationImpl< 3, SolidMesh3D >;
    } // namespace internal
} // namespace geode
