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

#include <absl/container/linked_hash_map.h>
#include <absl/strings/str_cat.h>

#include <geode/basic/uuid.hpp>

#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/topology/internal/topology_helpers.hpp>

namespace geode
{
    namespace internal
    {
        // Checks on the Corners and Lines of a unique vertex, shared by the
        // models having Corners and Lines (Section and Wire).

        template < typename Model >
        [[nodiscard]] std::optional< std::string >
            unique_vertex_has_multiple_corners_message(
                const Model& model, index_t unique_vertex_index )
        {
            bool corner_found{ false };
            for( const auto& cmv :
                model.component_mesh_vertices( unique_vertex_index ) )
            {
                if( cmv.component_id.type
                        != Corner< Model::dim >::component_type_static()
                    || !model.corner( cmv.component_id.id ).is_active() )
                {
                    continue;
                }
                if( corner_found )
                {
                    return absl::StrCat( "unique vertex ", unique_vertex_index,
                        " is part of several Corners." );
                }
                corner_found = true;
            }
            return std::nullopt;
        }

        template < typename Model >
        [[nodiscard]] std::optional< std::string >
            corner_has_multiple_embeddings_message(
                const Model& model, index_t unique_vertex_index )
        {
            for( const auto& cmv :
                model.component_mesh_vertices( unique_vertex_index ) )
            {
                if( cmv.component_id.type
                        == Corner< Model::dim >::component_type_static()
                    && model.corner( cmv.component_id.id ).is_active()
                    && model.nb_embeddings( cmv.component_id.id ) > 1 )
                {
                    return absl::StrCat( "unique vertex ", unique_vertex_index,
                        " is associated to Corner",
                        model.corner( cmv.component_id.id )
                            .name()
                            .value_or( cmv.component_id.id.string() ),
                        " (", cmv.component_id.id.string(),
                        "), which has several embeddings." );
                }
            }
            return std::nullopt;
        }

        template < typename Model >
        [[nodiscard]] std::optional< std::string >
            corner_is_not_internal_nor_boundary_message(
                const Model& model, index_t unique_vertex_index )
        {
            for( const auto& cmv :
                model.component_mesh_vertices( unique_vertex_index ) )
            {
                if( cmv.component_id.type
                        == Corner< Model::dim >::component_type_static()
                    && model.corner( cmv.component_id.id ).is_active()
                    && model.nb_embeddings( cmv.component_id.id ) < 1
                    && model.nb_incidences( cmv.component_id.id ) < 1 )
                {
                    return absl::StrCat( "unique vertex ", unique_vertex_index,
                        " is associated to Corner ",
                        model.corner( cmv.component_id.id )
                            .name()
                            .value_or( cmv.component_id.id.string() ),
                        " (", cmv.component_id.id.string(),
                        "), which is neither internal nor boundary." );
                }
            }
            return std::nullopt;
        }

        template < typename Model >
        [[nodiscard]] std::optional< std::string >
            corner_is_part_of_line_but_not_boundary_message(
                const Model& model, index_t unique_vertex_index )
        {
            for( const auto& cmv :
                model.component_mesh_vertices( unique_vertex_index ) )
            {
                if( cmv.component_id.type
                        != Corner< Model::dim >::component_type_static()
                    || !model.corner( cmv.component_id.id ).is_active() )
                {
                    continue;
                }
                const auto& corner_uuid = cmv.component_id.id;
                const auto& corner = model.corner( corner_uuid );
                absl::linked_hash_map< uuid, index_t > line_to_nb_cmvs;
                for( const auto& incident_line : model.incidences( corner ) )
                {
                    if( incident_line.is_active() )
                    {
                        line_to_nb_cmvs.try_emplace( incident_line.id(), 0 );
                    }
                }
                for( const auto& line :
                    model.component_mesh_vertices( unique_vertex_index ) )
                {
                    if( line.component_id.type
                        != Line< Model::dim >::component_type_static() )
                    {
                        continue;
                    }
                    if( !model.Relationships::is_boundary(
                            corner_uuid, line.component_id.id ) )
                    {
                        return absl::StrCat( "unique vertex ",
                            unique_vertex_index, " is associated with Corner ",
                            corner.name().value_or( corner_uuid.string() ),
                            " (", corner_uuid.string(), "), part of Line ",
                            model.line( line.component_id.id )
                                .name()
                                .value_or( line.component_id.id.string() ),
                            " (", line.component_id.id.string(),
                            "), but is not a boundary of the Line." );
                    }
                    if( model.line( line.component_id.id ).is_active() )
                    {
                        line_to_nb_cmvs.try_emplace( line.component_id.id, 0 )
                            .first->second++;
                    }
                }
                for( const auto& [line_id, nb_cmvs] : line_to_nb_cmvs )
                {
                    if( auto message =
                            wrong_nb_boundary_corner_line_cmvs_message( model,
                                unique_vertex_index, corner,
                                model.line( line_id ), nb_cmvs ) )
                    {
                        return message;
                    }
                }
            }
            return std::nullopt;
        }

        template < typename Model >
        [[nodiscard]] bool corner_topology_is_valid(
            const Model& model, index_t unique_vertex_index )
        {
            bool corner_found{ false };
            for( const auto& cmv :
                model.component_mesh_vertices( unique_vertex_index ) )
            {
                if( cmv.component_id.type
                        != Corner< Model::dim >::component_type_static()
                    || !model.corner( cmv.component_id.id ).is_active() )
                {
                    continue;
                }
                if( corner_found )
                {
                    return false;
                }
                corner_found = true;
                const auto& corner_uuid = cmv.component_id.id;
                if( model.nb_embeddings( corner_uuid ) > 1 )
                {
                    return false;
                }
                else if( model.nb_embeddings( corner_uuid ) != 1 )
                {
                    if( model.nb_incidences( corner_uuid ) < 1 )
                    {
                        return false;
                    }
                }
                else if( model.nb_incidences( corner_uuid ) > 1 )
                {
                    return false;
                }
            }
            return !corner_is_part_of_line_but_not_boundary_message(
                model, unique_vertex_index );
        }

        template < typename Model >
        [[nodiscard]] std::optional< std::string >
            vertex_has_lines_but_is_not_a_corner_message(
                const Model& model, index_t unique_vertex_index )
        {
            bool corner_found{ false };
            index_t nb_cmv_lines{ 0 };
            for( const auto& cmv :
                model.component_mesh_vertices( unique_vertex_index ) )
            {
                if( cmv.component_id.type
                        == Line< Model::dim >::component_type_static()
                    && model.line( cmv.component_id.id ).is_active() )
                {
                    nb_cmv_lines += 1;
                }
                else if( cmv.component_id.type
                         == Corner< Model::dim >::component_type_static() )
                {
                    corner_found = true;
                }
            }
            if( nb_cmv_lines > 1 && !corner_found )
            {
                return absl::StrCat( "unique vertex ", unique_vertex_index,
                    " is part of multiple Lines but is not a Corner." );
            }
            return std::nullopt;
        }

        // Fills the checks on the Corners shared by the Corners topology
        // results of the models having Corners and Lines: Corners meshes and
        // links, and checks on each unique vertex.
        template < typename Model, typename Result >
        void inspect_common_corners_topology(
            const Model& model, Result& result )
        {
            for( const auto& corner : model.active_corners() )
            {
                if( corner.mesh().nb_vertices() == 0 )
                {
                    result.corners_not_meshed.add_issue( corner.id(),
                        absl::StrCat( "Corner ",
                            corner.name().value_or( corner.id().string() ),
                            " (", corner.id().string(), ") is not meshed" ) );
                    continue;
                }
                auto corner_result =
                    model_component_vertices_not_associated_to_unique_vertices(
                        model, corner.component_id(), corner.mesh() );
                if( corner_result.nb_issues() != 0 )
                {
                    corner_result.set_description( absl::StrCat( "Corner ",
                        corner.name().value_or( corner.id().string() ), " (",
                        corner.id().string(), ")" ) );
                    result.corners_not_linked_to_a_unique_vertex
                        .add_issues_to_map(
                            corner.id(), std::move( corner_result ) );
                }
            }
            for( const auto unique_vertex_id :
                Range{ model.nb_unique_vertices() } )
            {
                add_unique_vertex_issue(
                    result.unique_vertices_linked_to_multiple_corners,
                    unique_vertex_id, [&] {
                        return unique_vertex_has_multiple_corners_message(
                            model, unique_vertex_id );
                    } );
                add_unique_vertex_issue(
                    result.unique_vertices_linked_to_multiple_internals_corner,
                    unique_vertex_id, [&] {
                        return corner_has_multiple_embeddings_message(
                            model, unique_vertex_id );
                    } );
                add_unique_vertex_issue(
                    result
                        .unique_vertices_linked_to_not_internal_nor_boundary_corner,
                    unique_vertex_id, [&] {
                        return corner_is_not_internal_nor_boundary_message(
                            model, unique_vertex_id );
                    } );
                add_unique_vertex_issue(
                    result.unique_vertices_linked_to_not_boundary_line_corner,
                    unique_vertex_id, [&] {
                        return corner_is_part_of_line_but_not_boundary_message(
                            model, unique_vertex_id );
                    } );
            }
        }

        // Fills the checks on the Lines meshes shared by the Lines topology
        // results of the models having Corners and Lines.
        // The is_required argument is a callable taking a Line and a vertex
        // index, telling if this mesh vertex has to be linked to a unique
        // vertex.
        template < typename Model, typename Result, typename Required >
        void inspect_lines_meshes(
            const Model& model, Result& result, const Required& is_required )
        {
            for( const auto& line : model.active_lines() )
            {
                if( line.mesh().nb_vertices() == 0
                    || line.mesh().nb_edges() == 0 )
                {
                    result.lines_not_meshed.add_issue( line.id(),
                        absl::StrCat( "Line ",
                            line.name().value_or( line.id().string() ), " (",
                            line.id().string(), ") is not meshed" ) );
                }
                auto line_result =
                    model_component_vertices_not_associated_to_unique_vertices(
                        model, line.component_id(), line.mesh(),
                        [&line, &is_required]( index_t vertex ) {
                            return is_required( line, vertex );
                        } );
                if( line_result.nb_issues() != 0 )
                {
                    line_result.set_description( absl::StrCat( "Line ",
                        line.name().value_or( line.id().string() ), " (",
                        line.id().string(), ")" ) );
                    result.lines_not_linked_to_a_unique_vertex
                        .add_issues_to_map(
                            line.id(), std::move( line_result ) );
                }
            }
        }

        template < typename Model, typename Result >
        void inspect_lines_meshes( const Model& model, Result& result )
        {
            inspect_lines_meshes(
                model, result, []( const auto& /*line*/, index_t /*vertex*/ ) {
                    return true;
                } );
        }
    } // namespace internal
} // namespace geode
