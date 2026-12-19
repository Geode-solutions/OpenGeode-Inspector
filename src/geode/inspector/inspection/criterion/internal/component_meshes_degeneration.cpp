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

#include <geode/inspector/inspection/criterion/internal/component_meshes_degeneration.hpp>

#include <exception>

#include <async++.h>

#include <geode/basic/logger.hpp>
#include <geode/basic/progress_logger.hpp>

#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/model/mixin/core/line.hpp>
#include <geode/model/mixin/core/surface.hpp>
#include <geode/model/representation/core/brep.hpp>
#include <geode/model/representation/core/section.hpp>
#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/inspection/criterion/degeneration/edgedcurve_degeneration.hpp>
#include <geode/inspector/inspection/criterion/degeneration/surface_degeneration.hpp>

namespace geode
{
    namespace internal
    {
        template < typename Model >
        void add_lines_small_edges( const Model& model,
            InspectionIssuesMap< index_t >& components_small_edges,
            double threshold )
        {
            std::vector<
                async::task< std::pair< uuid, InspectionIssues< index_t > > > >
                line_tasks;
            line_tasks.reserve( model.nb_active_lines() );
            ProgressLogger logger{ Logger::LEVEL::debug,
                "Inspecting lines small edges", model.nb_active_lines() };
            for( const auto& line : model.active_lines() )
            {
                line_tasks.emplace_back(
                    async::spawn( [&threshold, &line, &logger] {
                        const EdgedCurveDegeneration< Model::dim > inspector{
                            line.mesh()
                        };
                        std::pair< uuid, InspectionIssues< index_t > > result;
                        auto& [line_id, issues] = result;
                        line_id = line.id();
                        issues = inspector.small_edges( threshold );
                        issues.set_description( absl::StrCat( "Line ",
                            line.name().value_or( line.id().string() ), " (",
                            line.id().string(), ") small edges" ) );
                        logger.increment();
                        return result;
                    } ) );
            }
            for( auto& task :
                async::when_all( line_tasks.begin(), line_tasks.end() ).get() )
            {
                auto [line_id, issues] = task.get();
                components_small_edges.add_issues_to_map(
                    line_id, std::move( issues ) );
            }
        }

        template < typename Model >
        ComponentMeshesDegeneration< Model >::ComponentMeshesDegeneration(
            const Model& model )
            : model_( model )
        {
        }
        template < typename Model >
        ComponentMeshesDegeneration< Model >::~ComponentMeshesDegeneration()
        {
            for( const auto& surface_id : enabled_edges_surfaces_ )
            {
                model_.surface( surface_id ).mesh().disable_edges();
            }
        }

        template < typename Model >
        void ComponentMeshesDegeneration< Model >::add_small_edges(
            InspectionIssuesMap< index_t >& components_small_edges,
            double threshold ) const
        {
            add_lines_small_edges( model_, components_small_edges, threshold );
            std::vector< async::task<
                std::tuple< uuid, InspectionIssues< index_t >, bool > > >
                surface_tasks;
            surface_tasks.reserve( model_.nb_active_surfaces() );
            ProgressLogger logger{ Logger::LEVEL::debug,
                "Inspecting surfaces small edges",
                model_.nb_active_surfaces() };
            for( const auto& surface : model_.active_surfaces() )
            {
                surface_tasks.emplace_back( async::spawn( [&threshold, &surface,
                                                              &logger] {
                    const auto& mesh = surface.mesh();
                    std::tuple< uuid, InspectionIssues< index_t >, bool >
                        result;
                    auto& [surface_id, issues, edges_enabled] = result;
                    surface_id = surface.id();
                    {
                        const geode::SurfaceMeshDegeneration< Model::dim >
                            inspector{ mesh };
                        issues = inspector.small_edges( threshold );
                    }
                    // Last cancellation point: the edges enabled below must
                    // be recorded to be disabled later
                    logger.increment();
                    // Keep the edges referenced by the issues
                    if( issues.nb_issues() != 0 && !mesh.are_edges_enabled() )
                    {
                        mesh.enable_edges();
                        edges_enabled = true;
                    }
                    issues.set_description( absl::StrCat( "Surface ",
                        surface.name().value_or( surface.id().string() ), " (",
                        surface.id().string(), ") small facet edges" ) );
                    return result;
                } ) );
            }
            // Every successful task is recorded before rethrowing the first
            // exception, so that the edges it enabled are disabled later
            std::exception_ptr first_exception;
            for( auto& task :
                async::when_all( surface_tasks.begin(), surface_tasks.end() )
                    .get() )
            {
                try
                {
                    auto [surface_id, issues, edges_enabled] = task.get();
                    if( edges_enabled )
                    {
                        enabled_edges_surfaces_.emplace( surface_id );
                    }
                    components_small_edges.add_issues_to_map(
                        surface_id, std::move( issues ) );
                }
                catch( ... )
                {
                    if( !first_exception )
                    {
                        first_exception = std::current_exception();
                    }
                }
            }
            if( first_exception )
            {
                std::rethrow_exception( first_exception );
            }
        }

        template < typename Model >
        void ComponentMeshesDegeneration< Model >::add_degenerated_edges(
            InspectionIssuesMap< index_t >& components_degenerated_edges ) const
        {
            add_small_edges( components_degenerated_edges, GLOBAL_EPSILON );
        }

        template < typename Model >
        void ComponentMeshesDegeneration< Model >::add_small_height_polygons(
            InspectionIssuesMap< index_t >& components_small_polygons,
            double threshold ) const
        {
            std::vector<
                async::task< std::pair< uuid, InspectionIssues< index_t > > > >
                tasks;
            tasks.reserve( model_.nb_active_surfaces() );
            ProgressLogger logger{ Logger::LEVEL::debug,
                "Inspecting surfaces small height polygons",
                model_.nb_active_surfaces() };
            for( const auto& surface : model_.active_surfaces() )
            {
                tasks.emplace_back( async::spawn( [&threshold, &surface,
                                                      &logger] {
                    const geode::SurfaceMeshDegeneration< Model::dim >
                        inspector{ surface.mesh() };
                    std::pair< uuid, InspectionIssues< index_t > > result;
                    auto& [surface_id, issues] = result;
                    surface_id = surface.id();
                    issues = inspector.small_height_polygons( threshold );
                    issues.set_description( absl::StrCat( "Surface ",
                        surface.name().value_or( surface.id().string() ), " (",
                        surface.id().string(), ") small height polygons" ) );
                    logger.increment();
                    return result;
                } ) );
            }
            for( auto& task :
                async::when_all( tasks.begin(), tasks.end() ).get() )
            {
                auto [surface_id, issues] = task.get();
                components_small_polygons.add_issues_to_map(
                    surface_id, std::move( issues ) );
            }
        }

        template < typename Model >
        void ComponentMeshesDegeneration< Model >::add_degenerated_polygons(
            InspectionIssuesMap< index_t >& components_degenerated_polygons )
            const
        {
            add_small_height_polygons(
                components_degenerated_polygons, GLOBAL_EPSILON );
        }

        template < typename Model >
        const Model& ComponentMeshesDegeneration< Model >::model() const
        {
            return model_;
        }

        template void opengeode_inspector_inspection_api
            add_lines_small_edges< Wire >(
                const Wire&, InspectionIssuesMap< index_t >&, double );
        template void opengeode_inspector_inspection_api
            add_lines_small_edges< Section >(
                const Section&, InspectionIssuesMap< index_t >&, double );
        template void opengeode_inspector_inspection_api
            add_lines_small_edges< BRep >(
                const BRep&, InspectionIssuesMap< index_t >&, double );
        template class opengeode_inspector_inspection_api
            ComponentMeshesDegeneration< Section >;
        template class opengeode_inspector_inspection_api
            ComponentMeshesDegeneration< BRep >;
    } // namespace internal
} // namespace geode
