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

#include <geode/inspector/inspection/criterion/branching/wire_meshes_branching.hpp>

#include <geode/model/mixin/core/line.hpp>
#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/inspection/criterion/branching/edgedcurve_branching.hpp>

namespace geode
{
    index_t WireMeshesBranchingInspectionResult::nb_issues() const
    {
        return branching_vertices.nb_issues();
    }

    std::string WireMeshesBranchingInspectionResult::string() const
    {
        if( branching_vertices.nb_issues() != 0 )
        {
            return branching_vertices.string();
        }
        return "no branching vertices in model meshes \n";
    }

    std::string WireMeshesBranchingInspectionResult::inspection_type() const
    {
        return "branching inspection";
    }

    WireComponentMeshesBranching::WireComponentMeshesBranching(
        const Wire& wire )
        : wire_( wire )
    {
    }

    WireMeshesBranchingInspectionResult
        WireComponentMeshesBranching::inspect_branching_vertices() const
    {
        WireMeshesBranchingInspectionResult result;
        for( const auto& line : wire_.active_lines() )
        {
            const EdgedCurveBranching1D inspector{ line.mesh() };
            auto issues = inspector.branching_vertices();
            issues.set_description( absl::StrCat( "Line ",
                line.name().value_or( line.id().string() ), " (",
                line.id().string(), ") branching vertices" ) );
            result.branching_vertices.add_issues_to_map(
                line.id(), std::move( issues ) );
        }
        return result;
    }
} // namespace geode
