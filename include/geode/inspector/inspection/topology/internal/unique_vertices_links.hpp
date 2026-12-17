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

#include <absl/strings/str_cat.h>

#include <geode/basic/cancellation.hpp>
#include <geode/basic/range.hpp>

#include <geode/model/mixin/core/vertex_identifier.hpp>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    namespace internal
    {
        // Checks on the links between the unique vertices and the component
        // mesh vertices, shared by the model topology inspectors. The
        // component_nb_vertices argument is a callable returning the number of
        // vertices of the mesh of a ComponentID, std::nullopt if the component
        // does not exist in the model.

        // Unique vertex linked to the component mesh vertex, std::nullopt if
        // the component is not registered in the unique vertices
        template < typename Model >
        [[nodiscard]] std::optional< index_t > linked_unique_vertex_of(
            const Model& model, const ComponentMeshVertex& cmv )
        {
            try
            {
                return model.unique_vertex( cmv );
            }
            catch( const std::exception& )
            {
                return std::nullopt;
            }
        }

        template < typename NbVertices >
        [[nodiscard]] bool cmv_exists_in_model( const ComponentMeshVertex& cmv,
            const NbVertices& component_nb_vertices )
        {
            const auto nb_vertices = component_nb_vertices( cmv.component_id );
            return nb_vertices && cmv.vertex < nb_vertices.value();
        }

        template < typename Model, typename NbVertices >
        [[nodiscard]] bool
            unique_vertices_are_bijectively_linked_to_an_existing_component_vertex(
                const Model& model, const NbVertices& component_nb_vertices )
        {
            for( const auto uv_id : Range{ model.nb_unique_vertices() } )
            {
                Cancellation::check();
                const auto& unique_vertex_cmvs =
                    model.component_mesh_vertices( uv_id );
                if( unique_vertex_cmvs.empty() )
                {
                    return false;
                }
                for( const auto& cmv : unique_vertex_cmvs )
                {
                    if( !cmv_exists_in_model( cmv, component_nb_vertices ) )
                    {
                        return false;
                    }
                    if( model.component( cmv.component_id.id ).is_active()
                        && linked_unique_vertex_of( model, cmv ) != uv_id )
                    {
                        return false;
                    }
                }
            }
            return true;
        }

        template < typename Model, typename NbVertices >
        void add_unique_vertices_with_wrong_cmv_link( const Model& model,
            const NbVertices& component_nb_vertices,
            InspectionIssues< index_t >& not_linked_result,
            InspectionIssues< index_t >& linked_to_inexistant_result,
            InspectionIssues< index_t >& linked_to_nonbijective_result )
        {
            for( const auto uv_id : Range{ model.nb_unique_vertices() } )
            {
                Cancellation::check();
                const auto& unique_vertex_cmvs =
                    model.component_mesh_vertices( uv_id );
                if( unique_vertex_cmvs.empty() )
                {
                    not_linked_result.add_issue(
                        uv_id, absl::StrCat( "unique vertex ", uv_id,
                                   " is not linked to any mesh vertex." ) );
                    continue;
                }
                for( const auto& cmv : unique_vertex_cmvs )
                {
                    if( !cmv_exists_in_model( cmv, component_nb_vertices ) )
                    {
                        linked_to_inexistant_result.add_issue(
                            uv_id, absl::StrCat( "unique vertex ", uv_id,
                                       " is linked to inexistant mesh vertex [",
                                       cmv.string(), "]." ) );
                        continue;
                    }
                    if( !model.component( cmv.component_id.id ).is_active() )
                    {
                        continue;
                    }
                    const auto linked_unique_vertex =
                        linked_unique_vertex_of( model, cmv );
                    if( !linked_unique_vertex )
                    {
                        linked_to_inexistant_result.add_issue(
                            uv_id, absl::StrCat( "unique vertex ", uv_id,
                                       " is linked to inexistant mesh vertex [",
                                       cmv.string(), "]." ) );
                        continue;
                    }
                    if( linked_unique_vertex.value() != uv_id )
                    {
                        linked_to_nonbijective_result.add_issue( uv_id,
                            absl::StrCat( "unique vertex ", uv_id,
                                " is linked to mesh vertex [", cmv.string(),
                                "], but this mesh vertex is linked to "
                                "unique vertex ",
                                linked_unique_vertex.value(), "." ) );
                    }
                }
            }
        }

        template < typename Model, typename NbVertices >
        [[nodiscard]] bool has_link_beyond_component_mesh(
            const Model& model, const NbVertices& component_nb_vertices )
        {
            for( const auto uv_id : Range{ model.nb_unique_vertices() } )
            {
                Cancellation::check();
                for( const auto& cmv : model.component_mesh_vertices( uv_id ) )
                {
                    const auto nb_vertices =
                        component_nb_vertices( cmv.component_id );
                    if( nb_vertices && cmv.vertex >= nb_vertices.value() )
                    {
                        return true;
                    }
                }
            }
            return false;
        }
    } // namespace internal
} // namespace geode
