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

#include <geode/inspector/inspection/criterion/section_meshes_inspector.hpp>

#include <async++.h>

#include <geode/basic/logger.hpp>
#include <geode/basic/progress_logger.hpp>

#include <geode/inspector/inspection/internal/inspection_progress.hpp>

namespace geode
{
    index_t SectionMeshesInspectionResult::nb_issues() const
    {
        return unique_vertices_colocation.nb_issues()
               + meshes_colocation.nb_issues() + meshes_adjacencies.nb_issues()
               + meshes_degenerations.nb_issues()
               + meshes_intersections.nb_issues()
               + meshes_non_manifolds.nb_issues()
               + meshes_negative_elements.nb_issues()
               + meshes_orientability.nb_issues();
    }

    std::string SectionMeshesInspectionResult::string() const
    {
        return absl::StrCat( unique_vertices_colocation.string(),
            meshes_colocation.string(), meshes_adjacencies.string(),
            meshes_degenerations.string(), meshes_intersections.string(),
            meshes_non_manifolds.string(), meshes_negative_elements.string(),
            meshes_orientability.string() );
    }

    std::string SectionMeshesInspectionResult::inspection_type() const
    {
        return "model meshes inspection";
    }

    SectionMeshesInspector::SectionMeshesInspector( const Section& section )
        : SectionUniqueVerticesColocation( section ),
          SectionComponentMeshesAdjacency( section ),
          SectionComponentMeshesColocation( section ),
          SectionComponentMeshesDegeneration( section ),
          SectionComponentMeshesManifold( section ),
          SectionComponentMeshesNegativeElements( section ),
          SectionComponentMeshesOrientability( section ),
          SectionMeshesIntersections( section )
    {
    }

    SectionMeshesInspectionResult
        SectionMeshesInspector::inspect_section_meshes() const
    {
        SectionMeshesInspectionResult result;
        ProgressLogger progress{ Logger::LEVEL::debug,
            "Inspecting Section meshes", 8 };
        async::parallel_invoke(
            internal::inspection_task( progress, "Unique vertices colocation",
                [&result, this] {
                    result.unique_vertices_colocation =
                        inspect_unique_vertices();
                } ),
            internal::inspection_task( progress, "Meshes colocation",
                [&result, this] {
                    result.meshes_colocation =
                        inspect_meshes_point_colocations();
                } ),
            internal::inspection_task( progress, "Meshes adjacencies",
                [&result, this] {
                    result.meshes_adjacencies =
                        inspect_section_meshes_adjacencies();
                } ),
            internal::inspection_task( progress, "Meshes degenerations",
                [&result, this] {
                    result.meshes_degenerations =
                        inspect_elements_degeneration();
                } ),
            internal::inspection_task( progress, "Meshes intersections",
                [&result, this] {
                    result.meshes_intersections = inspect_intersections();
                } ),
            internal::inspection_task( progress, "Meshes non manifolds",
                [&result, this] {
                    result.meshes_non_manifolds = inspect_section_manifold();
                } ),
            internal::inspection_task( progress, "Meshes negative elements",
                [&result, this] {
                    result.meshes_negative_elements =
                        inspect_negative_elements();
                } ),
            internal::inspection_task(
                progress, "Meshes orientability", [&result, this] {
                    result.meshes_orientability = inspect_orientability();
                } ) );
        return result;
    }
} // namespace geode
