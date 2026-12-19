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

#include <geode/inspector/inspection/brep_inspector.hpp>

#include <async++.h>

#include <geode/basic/logger.hpp>
#include <geode/basic/progress_logger.hpp>

#include <geode/model/representation/core/brep.hpp>

#include <geode/inspector/inspection/internal/inspection_progress.hpp>

namespace geode
{
    index_t BRepInspectionResult::nb_issues() const
    {
        return meshes.nb_issues() + topology.nb_issues();
    }

    std::string BRepInspectionResult::string() const
    {
        return absl::StrCat( meshes.string(), topology.string() );
    }

    std::string BRepInspectionResult::inspection_type() const
    {
        return "Boundary Representation inspection";
    }

    BRepInspector::BRepInspector( const BRep& brep )
        : AddInspectors< BRep, BRepMeshesInspector, BRepTopologyInspector >{
              brep
          }
    {
    }

    BRepInspectionResult BRepInspector::inspect_brep() const
    {
        BRepInspectionResult result;
        ProgressLogger progress{ ProgressLogger::root, Logger::LEVEL::info,
            "Inspecting BRep", 2 };
        async::parallel_invoke( internal::inspection_task( progress, "Meshes",
                                    [&result, this] {
                                        result.meshes = inspect_brep_meshes();
                                    } ),
            internal::inspection_task( progress, "Topology", [&result, this] {
                result.topology = inspect_brep_topology();
            } ) );
        return result;
    }
} // namespace geode
