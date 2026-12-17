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

#include <geode/inspector/inspection/criterion/negative_elements/surface_negative_elements.hpp>

#include <geode/basic/cancellation.hpp>
#include <geode/basic/logger.hpp>
#include <geode/basic/pimpl_impl.hpp>
#include <geode/basic/uuid.hpp>

#include <geode/geometry/basic_objects/polygon.hpp>
#include <geode/geometry/basic_objects/triangle.hpp>
#include <geode/geometry/information.hpp>
#include <geode/geometry/sign.hpp>

#include <geode/mesh/core/surface_mesh.hpp>

namespace geode
{
    template < index_t dimension >
    class SurfaceMeshNegativeElements< dimension >::Impl
    {
    public:
        Impl( const SurfaceMesh< dimension >& mesh ) : mesh_( mesh ) {}

        bool mesh_has_negative_elements() const
        {
            if constexpr( dimension == 2 )
            {
                for( const auto polygon_id : Range{ mesh_.nb_polygons() } )
                {
                    Cancellation::check();
                    if( polygon_is_negative( polygon_id ) )
                    {
                        return true;
                    }
                }
            }
            return false;
        }

        InspectionIssues< index_t > negative_polygons() const
        {
            InspectionIssues< index_t > wrong_polygons{
                "negative area polygons"
            };
            if constexpr( dimension == 2 )
            {
                for( const auto polygon_id : Range{ mesh_.nb_polygons() } )
                {
                    Cancellation::check();
                    if( polygon_is_negative( polygon_id ) )
                    {
                        wrong_polygons.add_issue( polygon_id,
                            absl::StrCat( "negative polygon ", polygon_id ) );
                    }
                }
            }
            return wrong_polygons;
        }

    private:
        bool polygon_is_negative( index_t polygon_id ) const
        {
            if constexpr( dimension == 2 )
            {
                if( mesh_.nb_polygon_vertices( polygon_id ) == 3 )
                {
                    const auto vertices = mesh_.polygon_vertices( polygon_id );
                    return triangle_area_sign(
                               Triangle2D{ mesh_.point( vertices[0] ),
                                   mesh_.point( vertices[1] ),
                                   mesh_.point( vertices[2] ) } )
                           == SIGN::negative;
                }
                return polygon_area_sign( mesh_.polygon( polygon_id ) )
                       == SIGN::negative;
            }
            return false;
        }

    private:
        const SurfaceMesh< dimension >& mesh_;
    };

    template < index_t dimension >
    SurfaceMeshNegativeElements< dimension >::SurfaceMeshNegativeElements(
        const SurfaceMesh< dimension >& mesh )
        : impl_( mesh )
    {
    }

    template < index_t dimension >
    SurfaceMeshNegativeElements< dimension >::~SurfaceMeshNegativeElements() =
        default;

    template < index_t dimension >
    bool SurfaceMeshNegativeElements< dimension >::mesh_has_negative_elements()
        const
    {
        return impl_->mesh_has_negative_elements();
    }

    template < index_t dimension >
    InspectionIssues< index_t >
        SurfaceMeshNegativeElements< dimension >::negative_polygons() const
    {
        return impl_->negative_polygons();
    }

    template class opengeode_inspector_inspection_api
        SurfaceMeshNegativeElements< 2 >;
    template class opengeode_inspector_inspection_api
        SurfaceMeshNegativeElements< 3 >;
} // namespace geode
