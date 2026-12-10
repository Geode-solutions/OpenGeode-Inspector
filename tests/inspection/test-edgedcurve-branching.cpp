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

#include <geode/basic/assert.hpp>
#include <geode/basic/logger.hpp>

#include <geode/geometry/point.hpp>

#include <geode/mesh/builder/edged_curve_builder.hpp>
#include <geode/mesh/core/edged_curve.hpp>

#include <geode/inspector/inspection/edgedcurve_inspector.hpp>

template < geode::index_t dimension >
std::unique_ptr< geode::EdgedCurve< dimension > > create_curve()
{
    auto curve = geode::EdgedCurve< dimension >::create();
    auto builder = geode::EdgedCurveBuilder< dimension >::create( *curve );
    builder->create_vertices( 5 );
    for( const auto vertex : geode::Range{ 5 } )
    {
        geode::Point< dimension > point;
        point.set_value( 0, vertex );
        if constexpr( dimension > 1 )
        {
            point.set_value( 1, vertex % 2 );
        }
        builder->set_point( vertex, point );
    }
    builder->create_edge( 0, 1 );
    builder->create_edge( 1, 2 );
    builder->create_edge( 2, 3 );
    return curve;
}

template < geode::index_t dimension >
void check_no_branching()
{
    const auto curve = create_curve< dimension >();
    const geode::EdgedCurveBranching< dimension > branching_inspector{ *curve };
    geode::OpenGeodeInspectorInspectionException::test(
        !branching_inspector.mesh_has_branching_vertices(),
        "[Test] EdgedCurve is shown with branching vertices whereas it has "
        "none." );
    geode::OpenGeodeInspectorInspectionException::test(
        branching_inspector.branching_vertices().nb_issues() == 0,
        "[Test] EdgedCurve has more branching vertices than it should." );
}

template < geode::index_t dimension >
void check_branching()
{
    auto curve = create_curve< dimension >();
    auto builder = geode::EdgedCurveBuilder< dimension >::create( *curve );
    builder->create_edge( 1, 4 );

    const geode::EdgedCurveBranching< dimension > branching_inspector{ *curve };
    geode::OpenGeodeInspectorInspectionException::test(
        branching_inspector.mesh_has_branching_vertices(),
        "[Test] EdgedCurve is shown without branching vertices whereas it has "
        "one." );
    const auto branching_vertices = branching_inspector.branching_vertices();
    geode::OpenGeodeInspectorInspectionException::test(
        branching_vertices.nb_issues() == 1,
        "[Test] EdgedCurve has wrong number of branching vertices." );
    geode::OpenGeodeInspectorInspectionException::test(
        branching_vertices.issues()[0] == 1,
        "[Test] EdgedCurve has wrong branching vertices." );

    const geode::EdgedCurveInspector< dimension > inspector{ *curve };
    const auto result = inspector.inspect_edged_curve();
    geode::OpenGeodeInspectorInspectionException::test(
        result.branching_vertices.nb_issues() == 1,
        "[Test] EdgedCurve inspection has wrong number of branching "
        "vertices." );
    geode::OpenGeodeInspectorInspectionException::test( result.nb_issues() == 1,
        "[Test] EdgedCurve inspection has wrong number of issues." );
}

int main()
{
    try
    {
        geode::OpenGeodeInspectorInspectionLibrary::initialize();
        check_no_branching< 1 >();
        check_branching< 1 >();
        check_no_branching< 2 >();
        check_branching< 2 >();
        check_no_branching< 3 >();
        check_branching< 3 >();

        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
