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

#include <geode/inspector/validity/wire_validity.hpp>

#include <geode/inspector/inspection/wire_inspector.hpp>
#include <geode/inspector/validity/object_validity.hpp>

namespace
{
    template < typename Issues >
    void add_invalidity( const Issues& issues, geode::ObjectValidity& validity )
    {
        if( issues.nb_issues() > 0 )
        {
            validity.invalidities.push_back( issues.string() );
        }
    }

    void add_wire_meshes_invalidities(
        const geode::WireMeshesInspectionResult& inspection,
        geode::ObjectValidity& validity )
    {
        const auto& uv_coloc = inspection.unique_vertices_colocation;
        add_invalidity( uv_coloc.colocated_unique_vertices_groups, validity );
        add_invalidity(
            uv_coloc.unique_vertices_linked_to_different_points, validity );
        add_invalidity(
            inspection.meshes_colocation.colocated_points_groups, validity );
        add_invalidity(
            inspection.meshes_degenerations.degenerated_edges, validity );
        add_invalidity(
            inspection.meshes_branching.branching_vertices, validity );
    }

    void add_wire_topology_invalidities(
        const geode::WireTopologyInspectionResult& inspection,
        geode::ObjectValidity& validity )
    {
        const auto& corners = inspection.corners;
        add_invalidity( corners.corners_not_meshed, validity );
        add_invalidity(
            corners.corners_not_linked_to_a_unique_vertex, validity );
        add_invalidity(
            corners.unique_vertices_linked_to_multiple_corners, validity );
        add_invalidity(
            corners.unique_vertices_linked_to_multiple_internals_corner,
            validity );
        add_invalidity(
            corners.unique_vertices_linked_to_not_internal_nor_boundary_corner,
            validity );
        add_invalidity(
            corners.unique_vertices_linked_to_not_boundary_line_corner,
            validity );
        add_invalidity(
            corners.corners_incident_to_more_than_two_lines, validity );
        const auto& lines = inspection.lines;
        add_invalidity( lines.lines_not_meshed, validity );
        add_invalidity( lines.lines_not_linked_to_a_unique_vertex, validity );
        add_invalidity(
            lines.unique_vertices_linked_to_a_single_and_invalid_line,
            validity );
        add_invalidity(
            lines
                .unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner,
            validity );
        add_invalidity(
            lines.unique_vertices_linked_to_more_than_two_line_edges,
            validity );
        add_invalidity(
            inspection.unique_vertices_not_linked_to_any_component, validity );
        add_invalidity(
            inspection.unique_vertices_linked_to_inexistant_cmv, validity );
        add_invalidity(
            inspection.unique_vertices_nonbijectively_linked_to_cmv, validity );
        add_invalidity( inspection.disconnected_chains, validity );
        add_invalidity( inspection.closed_chains, validity );
    }
} // namespace

namespace geode
{
    ObjectValidity is_wire_valid( const Wire& wire )
    {
        const WireInspector wire_inspector{ wire };
        const auto inspection_result = wire_inspector.inspect_wire();
        ObjectValidity validity;
        add_wire_meshes_invalidities( inspection_result.meshes, validity );
        add_wire_topology_invalidities( inspection_result.topology, validity );
        return validity;
    }
} // namespace geode
