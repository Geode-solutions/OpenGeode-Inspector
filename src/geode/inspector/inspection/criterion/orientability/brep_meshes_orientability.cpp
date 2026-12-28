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

#include <geode/inspector/inspection/criterion/orientability/brep_meshes_orientability.hpp>

#include <absl/strings/str_cat.h>

#include <geode/basic/cancellation.hpp>
#include <geode/basic/pimpl_impl.hpp>

#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/core/brep.hpp>

#include <geode/inspector/inspection/criterion/orientability/surface_orientability.hpp>

namespace geode
{
    index_t BRepMeshesOrientabilityInspectionResult::nb_issues() const
    {
        return non_orientable_loops.nb_issues();
    }

    std::string BRepMeshesOrientabilityInspectionResult::string() const
    {
        if( non_orientable_loops.nb_issues() != 0 )
        {
            return non_orientable_loops.string();
        }
        return "no orientability issues in model meshes\n";
    }

    std::string BRepMeshesOrientabilityInspectionResult::inspection_type() const
    {
        return "orientability inspection";
    }

    class BRepComponentMeshesOrientability::Impl
    {
    public:
        explicit Impl( const BRep& brep ) : brep_( brep ) {}

        [[nodiscard]] BRepMeshesOrientabilityInspectionResult
            inspect_orientability() const
        {
            BRepMeshesOrientabilityInspectionResult result;
            for( const auto& surface : brep_.active_surfaces() )
            {
                Cancellation::check();
                const SurfaceMeshOrientability3D inspector{ surface.mesh() };
                auto issues = inspector.non_orientable_loops();
                issues.set_description( absl::StrCat( "Surface ",
                    surface.name().value_or( surface.id().string() ), " (",
                    surface.id().string(), ") non orientable polygons" ) );
                result.non_orientable_loops.add_issues_to_map(
                    surface.id(), std::move( issues ) );
            }
            return result;
        }

    private:
        const BRep& brep_;
    };

    BRepComponentMeshesOrientability::BRepComponentMeshesOrientability(
        const BRep& brep )
        : impl_{ brep }
    {
    }

    BRepComponentMeshesOrientability::~BRepComponentMeshesOrientability() =
        default;

    BRepMeshesOrientabilityInspectionResult
        BRepComponentMeshesOrientability::inspect_orientability() const
    {
        return impl_->inspect_orientability();
    }
} // namespace geode
