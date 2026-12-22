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
    /*!
     * Result of the inspection of the topology of the Blocks of a BRep, through
     * the unique vertices
     */
    struct opengeode_inspector_inspection_api BRepBlocksTopologyInspectionResult
    {
        /*!
         * InspectionIssues: the uuids of the active Blocks whose mesh has no
         * vertex or no polyhedron, when another active Block is meshed
         */
        InspectionIssues< uuid > some_blocks_not_meshed{
            "Blocks without mesh (uuid listed)"
        };
        /*!
         * InspectionIssues: the uuids of the Blocks with a boundary Surface not
         * linked to another boundary Surface by a Line (the Surface should not
         * be a boundary, or there is a hole in the boundaries of the Block)
         */
        InspectionIssues< uuid > wrong_block_boundary_surface{
            "Blocks with boundary surface(s) not linked to another boundary "
            "Surface by a line (Surface shouldn't be boundary or there is a "
            "hole in the block boundaries)"
        };
        /*!
         * InspectionIssuesMap: the vertices of the Block meshes that are not
         * linked to a unique vertex, by Block
         */
        InspectionIssuesMap< index_t > blocks_not_linked_to_a_unique_vertex{
            "Blocks mesh vertices not linked to unique vertices"
        };
        /*!
         * InspectionIssues: the uuids of the Blocks whose boundary Surfaces are
         * open along free Lines (see block_boundary_free_lines) or form several
         * parts, none enclosing all the others
         */
        InspectionIssues< uuid > blocks_with_not_closed_boundary_surfaces{
            "Blocks with non-closed boundary Surfaces"
        };
        /*!
         * InspectionIssues: the uuids of the Blocks split into several volumes
         * by internal Surfaces
         */
        InspectionIssues< uuid > blocks_split_by_internal_surfaces{
            "Blocks split into several volumes by internal Surfaces"
        };
        /*!
         * InspectionIssues: at most one issue, of index 0, when the Surfaces of
         * the ModelBoundaries are open along free Lines (see
         * model_boundaries_free_lines, which ignores the active status) or not
         * all linked together by Lines
         */
        InspectionIssues< index_t > model_boundaries_dont_form_a_closed_surface{
            "ModelBoundaries do not form a valid closed surface"
        };
        /*!
         * InspectionIssues: the unique vertices shared by two Blocks without a
         * boundary Surface or an incident Line of a Block
         */
        InspectionIssues< index_t >
            unique_vertices_part_of_two_blocks_and_no_boundary_surface{
                "unique vertices shared by two Blocks without a boundary "
                "Surface or incident Block Line"
            };
        /*!
         * InspectionIssues: the unique vertices in a Block with an incorrect
         * number of component mesh vertices
         */
        InspectionIssues< index_t >
            unique_vertices_with_incorrect_block_cmvs_count{
                "unique vertices in a Block with incorrect Component mesh "
                "vertices count"
            };
        /*!
         * InspectionIssues: the unique vertices linked to Surfaces with neither
         * boundary nor internal status
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_surface_with_wrong_relationship_to_blocks{
                "unique vertices linked to Surfaces with neither boundary nor "
                "internal status"
            };
        /*!
         * InspectionIssues: the unique vertices linked to a single Surface
         * which is invalid
         */
        InspectionIssues< index_t >
            unique_vertices_linked_to_a_single_and_invalid_surface{
                "unique vertices linked to a single Surface that is invalid"
            };
        /*!
         * InspectionIssues: the unique vertices linked to several Surfaces in
         * an invalid way
         */
        InspectionIssues< index_t >
            unique_vertex_linked_to_multiple_invalid_surfaces{
                "unique vertices linked to multiple Surfaces in an invalid way"
            };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the topology of the Blocks of a BRep through the unique
     * vertices: the boundary Surfaces of each Block are closed, and the unique
     * vertices shared by Blocks are consistent with the Surfaces and Lines
     * around
     */
    class opengeode_inspector_inspection_api BRepBlocksTopology
    {
    public:
        /*!
         * Create the inspector of the topology of the Blocks of this BRep
         */
        explicit BRepBlocksTopology( const BRep& brep );

        /*!
         * Return true if the unique vertex is a valid Blocks vertex: it is
         * consistent with the Blocks, the boundary Surfaces and the Lines
         * around
         */
        [[nodiscard]] bool brep_blocks_topology_is_valid(
            index_t unique_vertex_index ) const;

        /*!
         * Return true if the mesh of the Block has vertices and polyhedra
         */
        [[nodiscard]] bool block_is_meshed( const Block3D& block ) const;

        /*!
         * Return true if every vertex of the mesh of the Block is linked to a
         * unique vertex
         */
        [[nodiscard]] bool block_vertices_are_associated_to_unique_vertices(
            const Block3D& block ) const;

        /*!
         * Return a message describing the problem if the unique vertex is
         * shared by two Blocks without a boundary Surface or a Line boundary to
         * one of the Blocks, std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            unique_vertex_is_part_of_two_blocks_and_no_boundary_surface(
                index_t unique_vertex_index ) const;

        /*!
         * Return a message describing the problem if the unique vertex is in a
         * Block with an incorrect number of component mesh vertices,
         * std::nullopt otherwise
         */
        [[nodiscard]] std::optional< std::string >
            unique_vertex_block_cmvs_count_is_incorrect(
                index_t unique_vertex_index ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a Surface with a wrong relationship to the Blocks: boundary of a
         * Block while in the Surfaces that should not be boundary, embedded in
         * a Block while dangling, or neither boundary of nor internal to a
         * Block without being dangling, std::nullopt otherwise. The second
         * argument gives the uuids of the Surfaces that should not be boundary
         * of any Block, the third one the uuids of the dangling Surfaces (which
         * should not be embedded in a Block)
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_surface_with_wrong_relationships_to_block(
                index_t unique_vertex_index,
                absl::Span< const uuid > not_boundaries_surfaces,
                absl::Span< const uuid > dangling_surface ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of a single Surface whose relationship to the Blocks is invalid (part
         * of more than two Blocks, not in exactly one Block while embedded,
         * ...), std::nullopt otherwise. Nothing is reported when the Surface is
         * in the second argument, the uuids of the Surfaces that should not be
         * boundary of any Block
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_invalid_single_surface(
                index_t unique_vertex_index,
                absl::Span< const uuid > not_boundaries_surfaces ) const;

        /*!
         * Return a message describing the problem if the unique vertex is part
         * of several Surfaces in an invalid way for the Blocks, std::nullopt
         * otherwise
         */
        [[nodiscard]] std::optional< std::string >
            vertex_is_part_of_invalid_multiple_surfaces(
                index_t unique_vertex_index ) const;

        /*!
         * Return the uuids of the free Lines of the boundaries of the Block:
         * the active Lines that are boundary of exactly one of the active
         * boundary Surfaces of the Block, each Line once, in the order they
         * are first met (boundary Surfaces of the Block, then boundary Lines
         * of each Surface). A Line boundary of a single Surface is not free
         * when the Surface mesh lies on both sides of it (seam), tested on the
         * first edge of the Line through the unique vertices; the Line is
         * reported free if it has no edge, if a vertex of this edge has no
         * unique vertex, if both vertices of this edge have the same unique
         * vertex or if the Surface mesh has no polygon. Limitation: only the
         * polygons around the Surface mesh vertices of one end of this edge
         * are looked at, so a seam whose two sides share their mesh vertices
         * without being adjacent (non-manifold mesh vertex) is reported free.
         * More generally, the Line is free whenever fewer than two border
         * edges of the Surface mesh lie on this edge (e.g. Surface vertices
         * not linked to unique vertices, or mesh not cut along the Line). The
         * result is empty if the Block has no active boundary Surface.
         * @exception OpenGeodeException if the polygon adjacencies of the
         * Surface mesh are invalid (the seam test walks the polygons around a
         * vertex) (data error)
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
         * Return the uuids of the free Lines of the ModelBoundaries: the Lines
         * that are boundary of exactly one of the Surfaces listed in the
         * ModelBoundaries of the model, a Surface listed several times being
         * counted once.
         * Unlike block_boundary_free_lines, this query ignores the active
         * status of the ModelBoundaries, of their Surfaces and of the Lines:
         * the ModelBoundaries describe the boundary of the whole model, which
         * does not change when a part of it is deactivated. In particular, a
         * model whose Block was deactivated keeps closed ModelBoundaries.
         * Seam Lines (with the same limitation), Lines without edge or unique
         * vertex, Line edges on a single unique vertex, Surfaces without
         * polygon and the order of the result (ModelBoundaries, then their
         * Surfaces, then the boundary Lines of each Surface, each Line once)
         * are handled as in block_boundary_free_lines. The result is empty if
         * the model has no ModelBoundary or if the ModelBoundaries have no
         * Surface.
         * @exception OpenGeodeException if the polygon adjacencies of a
         * Surface mesh are invalid (the seam test walks the polygons around a
         * vertex) (data error)
         */
        [[nodiscard]] std::vector< uuid > model_boundaries_free_lines() const;

        /*!
         * Return true if model_boundaries_free_lines returns no Line, in
         * particular if the ModelBoundaries have no Surface.
         */
        [[nodiscard]] bool model_boundaries_are_closed() const;

        /*!
         * Return the BRepBlocksTopologyInspectionResult: the Blocks that are
         * not meshed, not linked to unique vertices or with invalid boundaries,
         * and the unique vertices with an invalid link to a Block
         */
        [[nodiscard]] BRepBlocksTopologyInspectionResult inspect_blocks() const;

    private:
        const BRep& brep_;
    };
} // namespace geode