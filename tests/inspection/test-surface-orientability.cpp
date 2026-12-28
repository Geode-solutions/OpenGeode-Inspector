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

#include <algorithm>
#include <array>
#include <memory>
#include <vector>

#include <geode/basic/assert.hpp>
#include <geode/basic/logger.hpp>

#include <geode/geometry/point.hpp>

#include <geode/mesh/builder/triangulated_surface_builder.hpp>
#include <geode/mesh/core/triangulated_surface.hpp>

#include <geode/inspector/inspection/criterion/orientability/surface_orientability.hpp>

namespace
{
    using Triangles = std::vector< std::array< geode::index_t, 3 > >;

    // The last two triangles close the ring with a twist
    const Triangles mobius_strip{ { 0, 1, 2 }, { 1, 3, 2 }, { 2, 3, 4 },
        { 3, 5, 4 }, { 4, 5, 1 }, { 5, 0, 1 } };

    // The adjacencies are not computed: the inspection does not need them
    std::unique_ptr< geode::TriangulatedSurface3D > create_surface(
        const Triangles& triangles, geode::index_t nb_strips = 1 )
    {
        auto surface = geode::TriangulatedSurface3D::create();
        auto builder = geode::TriangulatedSurfaceBuilder3D::create( *surface );
        for( const auto strip : geode::Range{ nb_strips } )
        {
            const auto x = 100. * strip;
            builder->create_point( geode::Point3D{ { x, 0, 0 } } );
            builder->create_point( geode::Point3D{ { x, 0, 10 } } );
            builder->create_point( geode::Point3D{ { x + 10, 0, 0 } } );
            builder->create_point( geode::Point3D{ { x + 10, 0, 10 } } );
            builder->create_point( geode::Point3D{ { x + 5, 10, 0 } } );
            builder->create_point( geode::Point3D{ { x + 5, 10, 10 } } );
            builder->create_point( geode::Point3D{ { x + 5, 0, 20 } } );
        }
        for( const auto& triangle : triangles )
        {
            builder->create_triangle( triangle );
        }
        return surface;
    }

    void check_loops( const Triangles& triangles,
        const std::vector< std::vector< geode::index_t > >& expected_loops,
        std::string_view name,
        geode::index_t nb_strips = 1 )
    {
        const auto surface = create_surface( triangles, nb_strips );
        const geode::SurfaceMeshOrientability3D inspector{ *surface };
        const auto issues = inspector.non_orientable_loops();
        geode::OpenGeodeInspectorInspectionException::test(
            inspector.mesh_is_orientable() == expected_loops.empty(), "[", name,
            "] Wrong orientability" );
        auto loops = issues.issues();
        for( auto& loop : loops )
        {
            std::sort( loop.begin(), loop.end() );
        }
        geode::OpenGeodeInspectorInspectionException::test(
            loops == expected_loops, "[", name,
            "] Wrong non orientable loops: ", issues.string() );
    }

    Triangles mobius_strip_and( const std::array< geode::index_t, 3 >& added )
    {
        // Added first, to shift the polygon indices
        Triangles triangles{ added };
        triangles.insert(
            triangles.end(), mobius_strip.begin(), mobius_strip.end() );
        return triangles;
    }
} // namespace

void test_orientable()
{
    check_loops( {}, {}, "no triangle" );
    check_loops( { { 0, 1, 2 }, { 1, 3, 2 } }, {}, "well oriented" );
    check_loops( { { 0, 1, 2 }, { 1, 2, 3 } }, {}, "badly oriented" );
    // Ring without twist
    check_loops( { { 0, 1, 2 }, { 1, 3, 2 }, { 2, 3, 4 }, { 3, 5, 4 },
                     { 4, 5, 0 }, { 5, 1, 0 } },
        {}, "untwisted ring" );
}

void test_mobius_strip()
{
    check_loops( mobius_strip, { { 0, 1, 2, 3, 4, 5 } }, "Mobius strip" );
}

void test_loop_excludes_other_polygons()
{
    // Triangle 0 shares an edge with the strip, on its border
    check_loops( mobius_strip_and( { 1, 3, 6 } ), { { 1, 2, 3, 4, 5, 6 } },
        "triangle connected to the strip" );
}

void test_polygons_to_ignore()
{
    // Taken into account, they would hide the strip: one of its edges would
    // have three polygons
    check_loops( mobius_strip_and( { 1, 2, 2 } ), { { 1, 2, 3, 4, 5, 6 } },
        "degenerated triangle" );
    check_loops( mobius_strip_and( { 2, 1, 0 } ), { { 0, 2, 3, 4, 5, 6 } },
        "duplicated triangle" );
}

void test_non_manifold_edge()
{
    // Three triangles around edge (1, 2): the strip is open there
    check_loops( mobius_strip_and( { 1, 2, 6 } ), {},
        "strip cut by a non manifold edge" );
}

void test_two_strips()
{
    auto triangles = mobius_strip;
    for( const auto& triangle : mobius_strip )
    {
        triangles.push_back(
            { triangle[0] + 7, triangle[1] + 7, triangle[2] + 7 } );
    }
    check_loops( triangles, { { 0, 1, 2, 3, 4, 5 }, { 6, 7, 8, 9, 10, 11 } },
        "two strips", 2 );
}

int main()
{
    try
    {
        geode::OpenGeodeInspectorInspectionLibrary::initialize();
        test_orientable();
        test_mobius_strip();
        test_loop_excludes_other_polygons();
        test_polygons_to_ignore();
        test_non_manifold_edge();
        test_two_strips();

        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
