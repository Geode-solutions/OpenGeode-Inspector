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

#include <geode/inspector/inspection/criterion/orientability/section_meshes_orientability.hpp>

#include <absl/strings/str_cat.h>

#include <geode/basic/cancellation.hpp>
#include <geode/basic/pimpl_impl.hpp>

#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/core/section.hpp>

#include <geode/inspector/inspection/criterion/orientability/surface_orientability.hpp>

namespace geode
{
    index_t SectionMeshesOrientabilityInspectionResult::nb_issues() const
    {
        return non_orientable_loops.nb_issues();
    }

    std::string SectionMeshesOrientabilityInspectionResult::string() const
    {
        if( non_orientable_loops.nb_issues() != 0 )
        {
            return non_orientable_loops.string();
        }
        return "no orientability issues in model meshes\n";
    }

    std::string
        SectionMeshesOrientabilityInspectionResult::inspection_type() const
    {
        return "orientability inspection";
    }

    class SectionComponentMeshesOrientability::Impl
    {
    public:
        explicit Impl( const Section& section ) : section_( section ) {}

        [[nodiscard]] SectionMeshesOrientabilityInspectionResult
            inspect_orientability() const
        {
            SectionMeshesOrientabilityInspectionResult result;
            for( const auto& surface : section_.active_surfaces() )
            {
                Cancellation::check();
                const SurfaceMeshOrientability2D inspector{ surface.mesh() };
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
        const Section& section_;
    };

    SectionComponentMeshesOrientability::SectionComponentMeshesOrientability(
        const Section& section )
        : impl_{ section }
    {
    }

    SectionComponentMeshesOrientability::
        ~SectionComponentMeshesOrientability() = default;

    SectionMeshesOrientabilityInspectionResult
        SectionComponentMeshesOrientability::inspect_orientability() const
    {
        return impl_->inspect_orientability();
    }
} // namespace geode
