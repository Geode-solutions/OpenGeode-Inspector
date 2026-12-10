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

#pragma once

#include <array>

#include <absl/types/span.h>

#include <geode/geometry/point.hpp>

#include <geode/mesh/builder/edged_curve_builder.hpp>
#include <geode/mesh/builder/point_set_builder.hpp>
#include <geode/mesh/core/edged_curve.hpp>
#include <geode/mesh/core/point_set.hpp>

#include <geode/model/helpers/convert_to_wire.hpp>
#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/representation/builder/wire_builder.hpp>
#include <geode/model/representation/core/wire.hpp>

// Wires built in the tests: a valid one and wrong ones (branching,
// disconnected, degenerated edge). The position of the vertices of a Wire mesh
// is its curvilinear abscissa.
namespace wire_fixtures
{
    // Chain of 5 vertices at abscissas 0 to 4 with a Corner at each end and
    // one at the vertex 2: two Lines of two edges each.
    inline geode::Wire valid_wire()
    {
        auto curve = geode::EdgedCurve3D::create();
        auto curve_builder = geode::EdgedCurveBuilder3D::create( *curve );
        constexpr geode::index_t NB_VERTICES{ 5 };
        for( const auto vertex : geode::LRange{ NB_VERTICES } )
        {
            curve_builder->create_point( geode::Point3D{
                { static_cast< double >( vertex ), 0., 1. * vertex } } );
        }
        for( const auto vertex : geode::LRange{ NB_VERTICES - 1 } )
        {
            curve_builder->create_edge( vertex, vertex + 1 );
        }
        const std::array< geode::index_t, 1 > corner_vertices{ 2 };
        return geode::convert_curve_into_wire( *curve, corner_vertices );
    }

    inline const geode::Corner1D& add_corner( const geode::Wire& wire,
        geode::WireBuilder& builder,
        geode::index_t unique_vertex,
        double abscissa )
    {
        const auto& corner = wire.corner( builder.add_corner() );
        builder.corner_mesh_builder( corner )->create_point(
            geode::Point1D{ { abscissa } } );
        builder.set_unique_vertex(
            { corner.component_id(), 0 }, unique_vertex );
        return corner;
    }

    // A Line along the unique vertices, the mesh vertex i being at the
    // abscissa abscissas[i]
    inline const geode::Line1D& add_line( const geode::Wire& wire,
        geode::WireBuilder& builder,
        absl::Span< const geode::index_t > unique_vertices,
        absl::Span< const double > abscissas )
    {
        const auto& line = wire.line( builder.add_line() );
        auto line_builder = builder.line_mesh_builder( line );
        for( const auto vertex : geode::Indices{ unique_vertices } )
        {
            line_builder->create_point(
                geode::Point1D{ { abscissas[vertex] } } );
            builder.set_unique_vertex(
                { line.component_id(), vertex }, unique_vertices[vertex] );
            if( vertex != 0 )
            {
                line_builder->create_edge( vertex - 1, vertex );
            }
        }
        return line;
    }

    // A single Line between two Corners, on unique vertices 0 and 1
    inline void add_single_line_chain(
        const geode::Wire& wire, geode::WireBuilder& builder )
    {
        builder.create_unique_vertices( 2 );
        const std::array< geode::index_t, 2 > unique_vertices{ 0, 1 };
        const std::array< double, 2 > abscissas{ 0., 1. };
        const auto& line =
            add_line( wire, builder, unique_vertices, abscissas );
        builder.add_corner_line_boundary_relationship(
            add_corner( wire, builder, 0, 0. ), line );
        builder.add_corner_line_boundary_relationship(
            add_corner( wire, builder, 1, 1. ), line );
    }

    // Three Lines meeting at the same Corner (unique vertex 0)
    inline geode::Wire branching_wire()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        constexpr geode::index_t NB_BRANCHES{ 3 };
        builder.create_unique_vertices( NB_BRANCHES + 1 );
        const auto& center = add_corner( wire, builder, 0, 0. );
        for( const auto branch : geode::Range{ 1, NB_BRANCHES + 1 } )
        {
            const std::array< geode::index_t, 2 > unique_vertices{ 0, branch };
            const std::array< double, 2 > abscissas{ 0.,
                static_cast< double >( branch ) };
            const auto& line =
                add_line( wire, builder, unique_vertices, abscissas );
            builder.add_corner_line_boundary_relationship( center, line );
            builder.add_corner_line_boundary_relationship(
                add_corner( wire, builder, branch, abscissas[1] ), line );
        }
        return wire;
    }

    // Two chains of one Line, sharing no unique vertex
    inline geode::Wire disconnected_wire()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        constexpr geode::index_t NB_CHAINS{ 2 };
        builder.create_unique_vertices( 2 * NB_CHAINS );
        for( const auto chain : geode::Range{ NB_CHAINS } )
        {
            const std::array< geode::index_t, 2 > unique_vertices{ 2 * chain,
                2 * chain + 1 };
            const std::array< double, 2 > abscissas{ 10. * chain,
                10. * chain + 1. };
            const auto& line =
                add_line( wire, builder, unique_vertices, abscissas );
            builder.add_corner_line_boundary_relationship(
                add_corner( wire, builder, unique_vertices[0], abscissas[0] ),
                line );
            builder.add_corner_line_boundary_relationship(
                add_corner( wire, builder, unique_vertices[1], abscissas[1] ),
                line );
        }
        return wire;
    }

    // One Line of three vertices whose first edge has a null length
    inline geode::Wire degenerated_edge_wire()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        builder.create_unique_vertices( 3 );
        const std::array< geode::index_t, 3 > unique_vertices{ 0, 1, 2 };
        const std::array< double, 3 > abscissas{ 0., 0., 1. };
        const auto& line =
            add_line( wire, builder, unique_vertices, abscissas );
        builder.add_corner_line_boundary_relationship(
            add_corner( wire, builder, 0, 0. ), line );
        builder.add_corner_line_boundary_relationship(
            add_corner( wire, builder, 2, 1. ), line );
        return wire;
    }

    // One closed Line of three vertices and three edges, whose first vertex
    // is on the only Corner (one vertex of the Line on the unique vertex 0)
    inline geode::Wire closed_loop_wire_one_vertex()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        builder.create_unique_vertices( 3 );
        const std::array< geode::index_t, 3 > unique_vertices{ 0, 1, 2 };
        const std::array< double, 3 > abscissas{ 0., 1., 2. };
        const auto& line =
            add_line( wire, builder, unique_vertices, abscissas );
        auto line_builder = builder.line_mesh_builder( line );
        line_builder->create_edge( 2, 0 );
        builder.add_corner_line_boundary_relationship(
            add_corner( wire, builder, 0, 0. ), line );
        return wire;
    }

    // One closed Line whose two distinct ends (vertices 0 and 3, at the same
    // position) are linked to the unique vertex of the only Corner
    inline geode::Wire closed_loop_wire_two_vertices()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        builder.create_unique_vertices( 3 );
        const std::array< geode::index_t, 4 > unique_vertices{ 0, 1, 2, 0 };
        const std::array< double, 4 > abscissas{ 0., 1., 2., 0. };
        const auto& line =
            add_line( wire, builder, unique_vertices, abscissas );
        builder.add_corner_line_boundary_relationship(
            add_corner( wire, builder, 0, 0. ), line );
        return wire;
    }

    // Two Corners A (unique vertex 0) and B (unique vertex 1), Line 1 from A to
    // B and Line 2 from B back to A: a closed chain of two Lines
    inline geode::Wire closed_loop_wire_two_lines()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        builder.create_unique_vertices( 2 );
        const auto& corner_a = add_corner( wire, builder, 0, 0. );
        const auto& corner_b = add_corner( wire, builder, 1, 1. );
        const std::array< geode::index_t, 2 > forward{ 0, 1 };
        const std::array< double, 2 > forward_abscissas{ 0., 1. };
        const auto& line1 =
            add_line( wire, builder, forward, forward_abscissas );
        builder.add_corner_line_boundary_relationship( corner_a, line1 );
        builder.add_corner_line_boundary_relationship( corner_b, line1 );
        const std::array< geode::index_t, 2 > backward{ 1, 0 };
        const std::array< double, 2 > backward_abscissas{ 1., 0. };
        const auto& line2 =
            add_line( wire, builder, backward, backward_abscissas );
        builder.add_corner_line_boundary_relationship( corner_b, line2 );
        builder.add_corner_line_boundary_relationship( corner_a, line2 );
        return wire;
    }

    // One Line of three vertices between two Corners, with a third Corner
    // embedded in the Line on its middle vertex
    inline geode::Wire embedded_corner_wire()
    {
        geode::Wire wire;
        geode::WireBuilder builder{ wire };
        builder.create_unique_vertices( 3 );
        const std::array< geode::index_t, 3 > unique_vertices{ 0, 1, 2 };
        const std::array< double, 3 > abscissas{ 0., 1., 2. };
        const auto& line =
            add_line( wire, builder, unique_vertices, abscissas );
        builder.add_corner_line_boundary_relationship(
            add_corner( wire, builder, 0, 0. ), line );
        builder.add_corner_line_boundary_relationship(
            add_corner( wire, builder, 2, 2. ), line );
        builder.add_corner_line_internal_relationship(
            add_corner( wire, builder, 1, 1. ), line );
        return wire;
    }
} // namespace wire_fixtures
