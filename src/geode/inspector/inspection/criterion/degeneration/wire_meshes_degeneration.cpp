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

#include <geode/inspector/inspection/criterion/degeneration/wire_meshes_degeneration.hpp>

#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/inspection/criterion/internal/component_meshes_degeneration.hpp>

namespace geode
{
    index_t WireMeshesDegenerationInspectionResult::nb_issues() const
    {
        return degenerated_edges.nb_issues();
    }

    std::string WireMeshesDegenerationInspectionResult::string() const
    {
        if( degenerated_edges.nb_issues() != 0 )
        {
            return degenerated_edges.string();
        }
        return "no degeneration issues in model meshes \n";
    }

    std::string WireMeshesDegenerationInspectionResult::inspection_type() const
    {
        return "degeneration inspection";
    }

    WireComponentMeshesDegeneration::WireComponentMeshesDegeneration(
        const Wire& wire )
        : wire_( wire )
    {
    }

    WireMeshesDegenerationInspectionResult
        WireComponentMeshesDegeneration::inspect_elements_degeneration() const
    {
        WireMeshesDegenerationInspectionResult result;
        internal::add_lines_small_edges(
            wire_, result.degenerated_edges, GLOBAL_EPSILON );
        return result;
    }
} // namespace geode
