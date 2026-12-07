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
#include <utility>
#include <vector>

#include <geode/basic/uuid.hpp>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    FORWARD_DECLARATION_DIMENSION_CLASS( Block );
    ALIAS_3D( Block );
    struct ComponentMeshVertex;
    class BRep;
} // namespace geode

namespace geode
{
    struct opengeode_inspector_inspection_api BRepBlocksTopologyInspectionResult
    {
        InspectionIssues< uuid > some_blocks_not_meshed{
            "Blocks without mesh (uuid listed)"
        };
        InspectionIssues< uuid > wrong_block_boundary_surface{
            "Blocks with boundary surface(s) not linked to another boundary "
            "Surface by a line (Surface shouldn't be boundary or there is a "
            "hole in the block boundaries)"
        };
        InspectionIssuesMap< index_t > blocks_not_linked_to_a_unique_vertex{
            "Blocks mesh vertices not linked to unique vertices"
        };
        InspectionIssues< uuid > blocks_with_not_closed_boundary_surfaces{
            "Blocks with non-closed boundary Surfaces"
        };
        InspectionIssues< uuid > blocks_split_by_internal_surfaces{
            "Blocks split into several volumes by internal Surfaces"
        };
        InspectionIssues< index_t > model_boundaries_dont_form_a_closed_surface{
            "ModelBoundaries do not form a valid closed surface"
        };
        InspectionIssues< index_t >
            unique_vertices_part_of_two_blocks_and_no_boundary_surface{
                "unique vertices shared by two Blocks without a boundary "
                "Surface or incident Block Line"
            };
        InspectionIssues< index_t >
            unique_vertices_with_incorrect_block_cmvs_count{
                "unique vertices in a Block with incorrect Component mesh "
                "vertices count"
            };
        InspectionIssues< index_t >
            unique_vertices_linked_to_surface_with_wrong_relationship_to_blocks{
                "unique vertices linked to Surfaces with neither boundary nor "
                "internal status"
            };
        InspectionIssues< index_t >
            unique_vertices_linked_to_a_single_and_invalid_surface{
                "unique vertices linked to a single Surface that is invalid"
            };
        InspectionIssues< index_t >
            unique_vertex_linked_to_multiple_invalid_surfaces{
                "unique vertices linked to multiple Surfaces in an invalid way"
            };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Class for inspecting the topology of a BRep model blocks through
     * their unique vertices
     */
    class opengeode_inspector_inspection_api BRepBlocksTopology
    {
    public:
        explicit BRepBlocksTopology( const BRep& brep );

        [[nodiscard]] bool brep_blocks_topology_is_valid(
            index_t unique_vertex_index ) const;

        [[nodiscard]] bool block_is_meshed( const Block3D& block ) const;

        [[nodiscard]] bool block_vertices_are_associated_to_unique_vertices(
            const Block3D& block ) const;

        [[nodiscard]] std::optional< std::string >
            unique_vertex_is_part_of_two_blocks_and_no_boundary_surface(
                index_t unique_vertex_index ) const;

        [[nodiscard]] std::optional< std::string >
            unique_vertex_block_cmvs_count_is_incorrect(
                index_t unique_vertex_index ) const;

        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_surface_with_wrong_relationships_to_block(
                index_t unique_vertex_index,
                absl::Span< const uuid > not_boundaries_surfaces,
                absl::Span< const uuid > dangling_surface ) const;

        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_invalid_single_surface(
                index_t unique_vertex_index,
                absl::Span< const uuid > not_boundaries_surfaces ) const;

        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_invalid_multiple_surfaces(
                index_t unique_vertex_index ) const;

        /*!
         * Return the free Lines of the boundaries of a Block: the active
         * Lines that are boundary of exactly one of the active boundary
         * Surfaces of the Block.
         * A Line boundary of a single Surface is not free when the Surface
         * mesh lies on both sides of it (seam): this is tested on the first
         * edge of the Line, through the unique vertices. The Line is reported
         * free if it has no edge, if one vertex of this edge has no unique
         * vertex, if both vertices of this edge have the same unique vertex
         * or if the Surface is not meshed.
         * Limitation: only the polygons around the Surface mesh vertices of
         * one end of this edge are looked at. A seam whose two sides share
         * their mesh vertices without being adjacent (non-manifold mesh
         * vertex) is reported free. More generally, the Line is free
         * whenever fewer than two border edges of the Surface mesh lie on
         * this edge (e.g. Surface vertices not linked to unique vertices, or
         * mesh not cut along the Line).
         * Throw an OpenGeodeException if the polygon adjacencies of the
         * Surface mesh are invalid (the seam test walks the polygons around
         * a vertex).
         * Lines are returned once, in the order they are first met (boundary
         * Surfaces of the Block, then boundary Lines of each Surface).
         * The result is empty if the Block has no active boundary Surface.
         */
        [[nodiscard]] std::vector< uuid > block_boundary_free_lines(
            const Block3D& block ) const;

        /*!
         * Return true if block_boundary_free_lines returns no Line, in
         * particular if the Block has no active boundary Surface.
         */
        [[nodiscard]] bool block_boundaries_are_closed(
            const Block3D& block ) const;

        /*!
         * Return the free Lines of the ModelBoundaries: the Lines that are
         * boundary of exactly one of the Surfaces listed in the
         * ModelBoundaries of the model, a Surface listed several times being
         * counted once.
         * Unlike block_boundary_free_lines, this query ignores the active
         * status of the ModelBoundaries, of their Surfaces and of the Lines:
         * the ModelBoundaries describe the boundary of the whole model, which
         * does not change when a part of it is deactivated. In particular, a
         * model whose Block was deactivated keeps closed ModelBoundaries.
         * Seam Lines (with the same limitation and exception), Lines without
         * edge or unique vertex, Line edges on a single unique vertex, Surfaces
         * without mesh and the order of the result (ModelBoundaries, then
         * their Surfaces, then the boundary Lines of each Surface) are handled
         * as in block_boundary_free_lines. The result is empty if the model
         * has no ModelBoundary or if the ModelBoundaries have no Surface.
         */
        [[nodiscard]] std::vector< uuid > model_boundaries_free_lines() const;

        /*!
         * Return true if model_boundaries_free_lines returns no Line, in
         * particular if the ModelBoundaries have no Surface.
         */
        [[nodiscard]] bool model_boundaries_are_closed() const;

        [[nodiscard]] BRepBlocksTopologyInspectionResult inspect_blocks() const;

    private:
        const BRep& brep_;
    };
} // namespace geode