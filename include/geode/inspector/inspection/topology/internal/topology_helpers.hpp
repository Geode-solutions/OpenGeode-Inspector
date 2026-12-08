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

#include <optional>
#include <string>

#include <absl/types/span.h>

#include <geode/basic/algorithm.hpp>
#include <geode/model/mixin/core/component_type.hpp>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    FORWARD_DECLARATION_DIMENSION_CLASS( Corner );
    FORWARD_DECLARATION_DIMENSION_CLASS( Line );
    ALIAS_1D_AND_2D_AND_3D( Corner );
    ALIAS_1D_AND_2D_AND_3D( Line );
    class BRep;
    class Section;
    class Wire;
    struct uuid;
    struct ComponentMeshVertex;
    struct ComponentID;
    class VertexSet;
} // namespace geode

namespace geode
{
    namespace internal
    {
        [[nodiscard]] bool brep_blocks_are_meshed( const BRep& brep );

        [[nodiscard]] bool section_surfaces_are_meshed(
            const Section& section );

        [[nodiscard]] std::optional< std::string >
            line_end_not_a_corner_message(
                const BRep& brep, index_t unique_vertex_index );

        [[nodiscard]] std::optional< std::string >
            line_end_not_a_corner_message(
                const Section& section, index_t unique_vertex_index );

        [[nodiscard]] std::optional< std::string >
            line_end_not_a_corner_message(
                const Wire& wire, index_t unique_vertex_index );

        [[nodiscard]] std::optional< std::string >
            wrong_nb_boundary_corner_line_cmvs_message( const BRep& brep,
                index_t unique_vertex_index,
                const Corner3D& corner,
                const Line3D& line,
                index_t nb_line_cmvs );

        [[nodiscard]] std::optional< std::string >
            wrong_nb_boundary_corner_line_cmvs_message( const Section& section,
                index_t unique_vertex_index,
                const Corner2D& corner,
                const Line2D& line,
                index_t nb_line_cmvs );

        [[nodiscard]] std::optional< std::string >
            wrong_nb_boundary_corner_line_cmvs_message( const Wire& wire,
                index_t unique_vertex_index,
                const Corner1D& corner,
                const Line1D& line,
                index_t nb_line_cmvs );

        template < typename Model >
        [[nodiscard]] std::vector< uuid > components_uuids( const Model& model,
            index_t unique_vertex_index,
            const geode::ComponentType& type )
        {
            std::vector< uuid > component_uuids;
            for( const auto& cmv :
                model.component_mesh_vertices( unique_vertex_index ) )
            {
                if( cmv.component_id.type == type )
                {
                    component_uuids.push_back( cmv.component_id.id );
                }
            }
            sort_unique( component_uuids );
            return component_uuids;
        }

        // The is_required argument is a callable telling if a mesh vertex
        // has to be linked to a unique vertex.
        template < typename Model, typename Mesh, typename Required >
        bool model_component_vertices_are_associated_to_unique_vertices(
            const Model& model,
            const ComponentID& component_id,
            const Mesh& component_mesh,
            const Required& is_required )
        {
            for( const auto component_vertex :
                Range{ component_mesh.nb_vertices() } )
            {
                if( is_required( component_vertex )
                    && model.unique_vertex( { component_id, component_vertex } )
                           == NO_ID )
                {
                    return false;
                }
            }
            return true;
        }

        template < typename Model, typename Mesh >
        bool model_component_vertices_are_associated_to_unique_vertices(
            const Model& model,
            const ComponentID& component_id,
            const Mesh& component_mesh )
        {
            return model_component_vertices_are_associated_to_unique_vertices(
                model, component_id, component_mesh, []( index_t ) {
                    return true;
                } );
        }

        template < typename Model, typename Mesh, typename Required >
        [[nodiscard]] InspectionIssues< index_t >
            model_component_vertices_not_associated_to_unique_vertices(
                const Model& model,
                const ComponentID& component_id,
                const Mesh& component_mesh,
                const Required& is_required )
        {
            InspectionIssues< index_t > result;
            for( const auto vertex_id : Range{ component_mesh.nb_vertices() } )
            {
                if( !is_required( vertex_id ) )
                {
                    continue;
                }
                ComponentMeshVertex component_mesh_vertex{ component_id,
                    vertex_id };
                if( model.unique_vertex( component_mesh_vertex ) == NO_ID )
                {
                    result.add_issue(
                        vertex_id, absl::StrCat( "vertex '", vertex_id,
                                       " is not linked to a unique vertex." ) );
                }
            }
            return result;
        }

        template < typename Model, typename Mesh >
        [[nodiscard]] InspectionIssues< index_t >
            model_component_vertices_not_associated_to_unique_vertices(
                const Model& model,
                const ComponentID& component_id,
                const Mesh& component_mesh )
        {
            return model_component_vertices_not_associated_to_unique_vertices(
                model, component_id, component_mesh, []( index_t ) {
                    return true;
                } );
        }

        // Adds the issue found by the check on the unique vertex, if any.
        // Each check is protected on its own: if it throws because of wrong
        // links between the unique vertex and the components (reported by the
        // unique vertices inspection), the other checks still fill the result.
        template < typename Check >
        void add_unique_vertex_issue( InspectionIssues< index_t >& issues,
            index_t unique_vertex_id,
            const Check& check )
        {
            try
            {
                if( const auto problem_message = check() )
                {
                    issues.add_issue(
                        unique_vertex_id, problem_message.value() );
                }
            }
            catch( const std::exception& )
            {
                // Wrong links to components are reported by the unique
                // vertices inspection
            }
        }
    } // namespace internal
} // namespace geode