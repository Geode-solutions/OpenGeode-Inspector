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

#include <geode/inspector/inspection/topology/section_topology.hpp>

#include <functional>

#include <async++.h>

#include <geode/basic/cancellation.hpp>
#include <geode/basic/logger.hpp>
#include <geode/basic/pimpl_impl.hpp>
#include <geode/basic/progress_logger.hpp>

#include <geode/mesh/core/edged_curve.hpp>
#include <geode/mesh/core/point_set.hpp>
#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/core/section.hpp>

#include <geode/inspector/inspection/topology/internal/unique_vertices_links.hpp>

#include <geode/inspector/inspection/internal/inspection_progress.hpp>

namespace geode
{
    index_t SectionTopologyInspectionResult::nb_issues() const
    {
        return corners.nb_issues() + lines.nb_issues() + surfaces.nb_issues()
               + unique_vertices_not_linked_to_any_component.nb_issues()
               + unique_vertices_linked_to_inexistant_cmv.nb_issues()
               + unique_vertices_nonbijectively_linked_to_cmv.nb_issues();
    }

    std::string SectionTopologyInspectionResult::string() const
    {
        return absl::StrCat( corners.string(), lines.string(),
            surfaces.string(),
            unique_vertices_not_linked_to_any_component.string(),
            unique_vertices_linked_to_inexistant_cmv.string(),
            unique_vertices_nonbijectively_linked_to_cmv.string() );
    }

    std::string SectionTopologyInspectionResult::inspection_type() const
    {
        return "Model topology inspection";
    }

    class SectionTopologyInspector::Impl
    {
    public:
        Impl( const Section& section ) : section_( section ) {}

        bool
            section_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex()
                const
        {
            return internal::
                unique_vertices_are_bijectively_linked_to_an_existing_component_vertex(
                    section_, nb_vertices_getter() );
        }

        void add_unique_vertices_with_wrong_cmv_link(
            SectionTopologyInspectionResult& section_issues ) const
        {
            internal::add_unique_vertices_with_wrong_cmv_link( section_,
                nb_vertices_getter(),
                section_issues.unique_vertices_not_linked_to_any_component,
                section_issues.unique_vertices_linked_to_inexistant_cmv,
                section_issues.unique_vertices_nonbijectively_linked_to_cmv );
        }

        bool section_topology_is_valid(
            const SectionTopologyInspector& section_topology_inspector ) const
        {
            if( section_.nb_unique_vertices() == 0 )
            {
                return false;
            }
            if( !section_meshed_components_are_linked_to_unique_vertices(
                    section_topology_inspector ) )
            {
                return false;
            }
            if( !section_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex() )
            {
                return false;
            }
            for( const auto unique_vertex_id :
                Range{ section_.nb_unique_vertices() } )
            {
                Cancellation::check();
                try
                {
                    if( !section_topology_inspector
                            .section_corner_topology_is_valid(
                                unique_vertex_id )
                        || !section_topology_inspector
                            .section_lines_topology_is_valid( unique_vertex_id )
                        || !section_topology_inspector
                            .section_vertex_surfaces_topology_is_valid(
                                unique_vertex_id ) )
                    {
                        return false;
                    }
                }
                catch( const std::exception& )
                {
                    // Wrong links to components
                    return false;
                }
            }
            return true;
        }

        SectionTopologyInspectionResult inspect_section_topology(
            const SectionTopologyInspector& section_topology_inspector ) const
        {
            SectionTopologyInspectionResult result;
            // One step for the unique vertices links, one per component
            // inspection
            ProgressLogger progress{ ProgressLogger::root, Logger::LEVEL::info,
                "Inspecting Section topology", 4 };
            internal::inspection_step(
                progress, "Unique vertices links", [this, &result] {
                    add_unique_vertices_with_wrong_cmv_link( result );
                } );
            if( has_link_beyond_component_mesh() )
            {
                Logger::warning( "[SectionTopologyInspector] Unique vertices "
                                 "are linked to vertices beyond their "
                                 "component mesh, component topology "
                                 "inspections are skipped" );
                progress.increment( 3 );
                return result;
            }
            async::parallel_invoke(
                internal::inspection_task( progress, "Corners topology",
                    [&result, &section_topology_inspector] {
                        result.corners = section_topology_inspector
                                             .inspect_corners_topology();
                    } ),
                internal::inspection_task( progress, "Lines topology",
                    [&result, &section_topology_inspector] {
                        result.lines =
                            section_topology_inspector.inspect_lines_topology();
                    } ),
                internal::inspection_task( progress, "Surfaces topology",
                    [&result, &section_topology_inspector] {
                        result.surfaces =
                            section_topology_inspector.inspect_surfaces();
                    } ) );
            return result;
        }

    private:
        std::optional< index_t > component_nb_vertices(
            const ComponentID& component_id ) const
        {
            if( component_id.type == Corner2D::component_type_static()
                && section_.has_corner( component_id.id ) )
            {
                return section_.corner( component_id.id ).mesh().nb_vertices();
            }
            if( component_id.type == Line2D::component_type_static()
                && section_.has_line( component_id.id ) )
            {
                return section_.line( component_id.id ).mesh().nb_vertices();
            }
            if( component_id.type == Surface2D::component_type_static()
                && section_.has_surface( component_id.id ) )
            {
                return section_.surface( component_id.id ).mesh().nb_vertices();
            }
            return std::nullopt;
        }

        bool has_link_beyond_component_mesh() const
        {
            return internal::has_link_beyond_component_mesh(
                section_, nb_vertices_getter() );
        }

        std::function< std::optional< index_t >( const ComponentID& ) >
            nb_vertices_getter() const
        {
            return [this]( const ComponentID& component_id ) {
                return component_nb_vertices( component_id );
            };
        }

        bool section_meshed_components_are_linked_to_unique_vertices(
            const SectionTopologyInspector& topology_inspector ) const
        {
            for( const auto& corner : section_.active_corners() )
            {
                if( topology_inspector.corner_is_meshed( corner )
                    && !topology_inspector
                        .corner_vertices_are_associated_to_unique_vertices(
                            corner ) )
                {
                    return false;
                }
            }
            for( const auto& line : section_.active_lines() )
            {
                if( topology_inspector.line_is_meshed( line )
                    && !topology_inspector
                        .line_vertices_are_associated_to_unique_vertices(
                            line ) )
                {
                    return false;
                }
            }
            for( const auto& surface : section_.active_surfaces() )
            {
                if( topology_inspector.surface_is_meshed( surface )
                    && !topology_inspector
                        .surface_vertices_are_associated_to_unique_vertices(
                            surface ) )
                {
                    return false;
                }
            }
            return true;
        }

    private:
        const Section& section_;
    };

    SectionTopologyInspector::SectionTopologyInspector( const Section& section )
        : SectionCornersTopology( section ),
          SectionLinesTopology( section ),
          SectionSurfacesTopology( section ),
          impl_( section )
    {
    }

    SectionTopologyInspector::~SectionTopologyInspector() = default;

    bool SectionTopologyInspector::section_topology_is_valid() const
    {
        return impl_->section_topology_is_valid( *this );
    }

    bool SectionTopologyInspector::
        section_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex()
            const
    {
        return impl_
            ->section_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex();
    }

    SectionTopologyInspectionResult
        SectionTopologyInspector::inspect_section_topology() const
    {
        return impl_->inspect_section_topology( *this );
    }
} // namespace geode
