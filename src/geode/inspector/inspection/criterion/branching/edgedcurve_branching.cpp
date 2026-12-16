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

#include <geode/inspector/inspection/criterion/branching/edgedcurve_branching.hpp>

#include <geode/basic/cancellation.hpp>
#include <geode/basic/pimpl_impl.hpp>

#include <geode/mesh/core/edged_curve.hpp>

namespace geode
{
    template < index_t dimension >
    class EdgedCurveBranching< dimension >::Impl
    {
    public:
        explicit Impl( const EdgedCurve< dimension >& mesh ) : mesh_( mesh ) {}

        bool mesh_has_branching_vertices() const
        {
            for( const auto vertex_id : Range{ mesh_.nb_vertices() } )
            {
                Cancellation::check();
                if( is_branching( vertex_id ) )
                {
                    return true;
                }
            }
            return false;
        }

        InspectionIssues< index_t > branching_vertices() const
        {
            InspectionIssues< index_t > issues{ "branching vertices" };
            for( const auto vertex_id : Range{ mesh_.nb_vertices() } )
            {
                Cancellation::check();
                if( is_branching( vertex_id ) )
                {
                    issues.add_issue( vertex_id,
                        absl::StrCat( "vertex ", vertex_id, " with ",
                            mesh_.edges_around_vertex( vertex_id ).size(),
                            " edges around it, at position [",
                            mesh_.point( vertex_id ).string(), "]" ) );
                }
            }
            return issues;
        }

    private:
        bool is_branching( index_t vertex_id ) const
        {
            return mesh_.edges_around_vertex( vertex_id ).size() > 2;
        }

    private:
        const EdgedCurve< dimension >& mesh_;
    };

    template < index_t dimension >
    EdgedCurveBranching< dimension >::EdgedCurveBranching(
        const EdgedCurve< dimension >& mesh )
        : impl_( mesh )
    {
    }

    template < index_t dimension >
    EdgedCurveBranching< dimension >::~EdgedCurveBranching() = default;

    template < index_t dimension >
    bool EdgedCurveBranching< dimension >::mesh_has_branching_vertices() const
    {
        return impl_->mesh_has_branching_vertices();
    }

    template < index_t dimension >
    InspectionIssues< index_t >
        EdgedCurveBranching< dimension >::branching_vertices() const
    {
        return impl_->branching_vertices();
    }

    template class opengeode_inspector_inspection_api EdgedCurveBranching< 1 >;
    template class opengeode_inspector_inspection_api EdgedCurveBranching< 2 >;
    template class opengeode_inspector_inspection_api EdgedCurveBranching< 3 >;
} // namespace geode
