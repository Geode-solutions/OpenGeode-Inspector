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

#include <geode/inspector/inspection/criterion/wire_meshes_inspector.hpp>

#include <async++.h>

#include <geode/basic/logger.hpp>
#include <geode/basic/progress_logger.hpp>

#include <geode/inspector/inspection/internal/inspection_progress.hpp>

namespace geode
{
    index_t WireMeshesInspectionResult::nb_issues() const
    {
        return unique_vertices_colocation.nb_issues()
               + meshes_colocation.nb_issues()
               + meshes_degenerations.nb_issues()
               + meshes_branching.nb_issues();
    }

    std::string WireMeshesInspectionResult::string() const
    {
        return absl::StrCat( unique_vertices_colocation.string(),
            meshes_colocation.string(), meshes_degenerations.string(),
            meshes_branching.string() );
    }

    std::string WireMeshesInspectionResult::inspection_type() const
    {
        return "model meshes inspection";
    }

    WireMeshesInspector::WireMeshesInspector( const Wire& wire )
        : WireUniqueVerticesColocation( wire ),
          WireComponentMeshesColocation( wire ),
          WireComponentMeshesDegeneration( wire ),
          WireComponentMeshesBranching( wire )
    {
    }

    WireMeshesInspectionResult WireMeshesInspector::inspect_wire_meshes() const
    {
        WireMeshesInspectionResult result;
        ProgressLogger progress{ ProgressLogger::root, Logger::LEVEL::info,
            "Inspecting Wire meshes", 4 };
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
            internal::inspection_task( progress, "Meshes degenerations",
                [&result, this] {
                    result.meshes_degenerations =
                        inspect_elements_degeneration();
                } ),
            internal::inspection_task(
                progress, "Meshes branching", [&result, this] {
                    result.meshes_branching = inspect_branching_vertices();
                } ) );
        return result;
    }
} // namespace geode
