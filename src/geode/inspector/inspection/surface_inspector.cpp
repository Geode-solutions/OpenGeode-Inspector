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

#include <geode/inspector/inspection/surface_inspector.hpp>

#include <async++.h>

#include <geode/basic/logger.hpp>
#include <geode/basic/progress_logger.hpp>

#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/inspector/inspection/internal/inspection_progress.hpp>

namespace geode
{
    index_t SurfaceInspectionResult::nb_issues() const
    {
        return polygon_edges_with_wrong_adjacency.nb_issues()
               + colocated_points_groups.nb_issues()
               + degenerated_edges.nb_issues()
               + degenerated_polygons.nb_issues()
               + non_manifold_edges.nb_issues()
               + non_manifold_vertices.nb_issues()
               + intersecting_elements.nb_issues()
               + negative_polygons.nb_issues()
               + non_orientable_loops.nb_issues()
               + isolated_vertices.nb_issues();
    }

    std::string SurfaceInspectionResult::string() const
    {
        return absl::StrCat( polygon_edges_with_wrong_adjacency.string(),
            colocated_points_groups.string(), degenerated_edges.string(),
            degenerated_polygons.string(), non_manifold_edges.string(),
            non_manifold_vertices.string(), intersecting_elements.string(),
            negative_polygons.string(), non_orientable_loops.string(),
            isolated_vertices.string() );
    }

    std::string SurfaceInspectionResult::inspection_type() const
    {
        return "surface inspection";
    }

    template < index_t dimension >
    SurfaceMeshInspector< dimension >::SurfaceMeshInspector(
        const SurfaceMesh< dimension >& mesh )
        : AddInspectors< SurfaceMesh< dimension >,
              SurfaceMeshAdjacency< dimension >,
              SurfaceMeshColocation< dimension >,
              SurfaceMeshDegeneration< dimension >,
              SurfaceMeshEdgeManifold< dimension >,
              SurfaceMeshVertexManifold< dimension >,
              SurfaceMeshIntersections< dimension >,
              SurfaceMeshNegativeElements< dimension >,
              SurfaceMeshOrientability< dimension >,
              SurfaceMeshIsolation< dimension > >{ mesh }
    {
    }

    template < index_t dimension >
    SurfaceInspectionResult
        SurfaceMeshInspector< dimension >::inspect_surface() const
    {
        SurfaceInspectionResult result;
        ProgressLogger progress{ Logger::LEVEL::debug, "Inspecting surface",
            10 };
        async::parallel_invoke(
            internal::counted_inspection_task( progress,
                [&result, this] {
                    result.polygon_edges_with_wrong_adjacency =
                        this->polygon_edges_with_wrong_adjacency();
                } ),
            internal::counted_inspection_task( progress,
                [&result, this] {
                    result.colocated_points_groups =
                        this->colocated_points_groups();
                } ),
            internal::counted_inspection_task( progress,
                [&result, this] {
                    result.degenerated_edges = this->degenerated_edges();
                } ),
            internal::counted_inspection_task( progress,
                [&result, this] {
                    result.degenerated_polygons = this->degenerated_polygons();
                } ),
            internal::counted_inspection_task( progress,
                [&result, this] {
                    result.non_manifold_edges = this->non_manifold_edges();
                } ),
            internal::counted_inspection_task( progress,
                [&result, this] {
                    result.non_manifold_vertices =
                        this->non_manifold_vertices();
                } ),
            internal::counted_inspection_task( progress,
                [&result, this] {
                    result.intersecting_elements =
                        this->intersecting_elements();
                } ),
            internal::counted_inspection_task( progress,
                [&result, this] {
                    result.negative_polygons = this->negative_polygons();
                } ),
            internal::counted_inspection_task( progress,
                [&result, this] {
                    result.non_orientable_loops = this->non_orientable_loops();
                } ),
            internal::counted_inspection_task( progress, [&result, this] {
                result.isolated_vertices = this->isolated_vertices();
            } ) );
        return result;
    }

    template class opengeode_inspector_inspection_api SurfaceMeshInspector< 2 >;
    template class opengeode_inspector_inspection_api SurfaceMeshInspector< 3 >;
} // namespace geode
