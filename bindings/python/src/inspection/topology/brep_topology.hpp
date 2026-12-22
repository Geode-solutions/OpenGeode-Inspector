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

#include "../../docstrings.hpp"
#include "component_remark.hpp"
#include <geode/bindings/python/doc.hpp>

#include <geode/model/representation/core/brep.hpp>

#include <geode/inspector/inspection/topology/brep_topology.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_brep_topology_inspector( pybind11::module& module )
    {
        auto corners_result =
            define_inspection_result< BRepCornersTopologyInspectionResult >(
                module, "BRepCornersTopologyInspectionResult",
                DOC( BRepCornersTopologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            BRepCornersTopologyInspectionResult, corners_not_meshed,
            DOC( BRepCornersTopologyInspectionResult, corners_not_meshed ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            BRepCornersTopologyInspectionResult,
            corners_not_linked_to_a_unique_vertex,
            DOC( BRepCornersTopologyInspectionResult,
                corners_not_linked_to_a_unique_vertex ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            BRepCornersTopologyInspectionResult,
            unique_vertices_linked_to_multiple_corners,
            DOC( BRepCornersTopologyInspectionResult,
                unique_vertices_linked_to_multiple_corners ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            BRepCornersTopologyInspectionResult,
            unique_vertices_linked_to_multiply_embedded_corner,
            DOC( BRepCornersTopologyInspectionResult,
                unique_vertices_linked_to_multiply_embedded_corner ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            BRepCornersTopologyInspectionResult,
            unique_vertices_linked_to_not_internal_nor_boundary_corner,
            DOC( BRepCornersTopologyInspectionResult,
                unique_vertices_linked_to_not_internal_nor_boundary_corner ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            BRepCornersTopologyInspectionResult,
            unique_vertices_linked_to_not_boundary_line_corner,
            DOC( BRepCornersTopologyInspectionResult,
                unique_vertices_linked_to_not_boundary_line_corner ) );

        auto lines_result =
            define_inspection_result< BRepLinesTopologyInspectionResult >(
                module, "BRepLinesTopologyInspectionResult",
                DOC( BRepLinesTopologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            BRepLinesTopologyInspectionResult, lines_not_meshed,
            DOC( BRepLinesTopologyInspectionResult, lines_not_meshed ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            BRepLinesTopologyInspectionResult, lines_not_embedded_nor_incident,
            DOC( BRepLinesTopologyInspectionResult,
                lines_not_embedded_nor_incident ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            BRepLinesTopologyInspectionResult, lines_multiply_embedded,
            DOC( BRepLinesTopologyInspectionResult, lines_multiply_embedded ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            BRepLinesTopologyInspectionResult,
            unique_vertices_linked_to_line_with_wrong_relationship_to_surface,
            DOC( BRepLinesTopologyInspectionResult,
                unique_vertices_linked_to_line_with_wrong_relationship_to_surface ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            BRepLinesTopologyInspectionResult,
            lines_not_linked_to_a_unique_vertex,
            DOC( BRepLinesTopologyInspectionResult,
                lines_not_linked_to_a_unique_vertex ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            BRepLinesTopologyInspectionResult,
            unique_vertices_linked_to_a_line_with_invalid_embeddings,
            DOC( BRepLinesTopologyInspectionResult,
                unique_vertices_linked_to_a_line_with_invalid_embeddings ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            BRepLinesTopologyInspectionResult,
            unique_vertices_linked_to_a_single_and_invalid_line,
            DOC( BRepLinesTopologyInspectionResult,
                unique_vertices_linked_to_a_single_and_invalid_line ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            BRepLinesTopologyInspectionResult,
            unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner,
            DOC( BRepLinesTopologyInspectionResult,
                unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            BRepLinesTopologyInspectionResult,
            line_edges_with_wrong_component_edges_around,
            DOC( BRepLinesTopologyInspectionResult,
                line_edges_with_wrong_component_edges_around ) );

        auto surfaces_result =
            define_inspection_result< BRepSurfacesTopologyInspectionResult >(
                module, "BRepSurfacesTopologyInspectionResult",
                DOC( BRepSurfacesTopologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( surfaces_result,
            BRepSurfacesTopologyInspectionResult, surfaces_not_meshed,
            DOC( BRepSurfacesTopologyInspectionResult, surfaces_not_meshed ) );
        INSPECTION_RESULT_MEMBER( surfaces_result,
            BRepSurfacesTopologyInspectionResult, surfaces_multiply_embedded,
            DOC( BRepSurfacesTopologyInspectionResult,
                surfaces_multiply_embedded ) );
        INSPECTION_RESULT_MEMBER( surfaces_result,
            BRepSurfacesTopologyInspectionResult,
            surfaces_not_linked_to_a_unique_vertex,
            DOC( BRepSurfacesTopologyInspectionResult,
                surfaces_not_linked_to_a_unique_vertex ) );
        INSPECTION_RESULT_MEMBER( surfaces_result,
            BRepSurfacesTopologyInspectionResult,
            unique_vertices_linked_to_a_surface_with_invalid_embbedings,
            DOC( BRepSurfacesTopologyInspectionResult,
                unique_vertices_linked_to_a_surface_with_invalid_embbedings ) );
        INSPECTION_RESULT_MEMBER( surfaces_result,
            BRepSurfacesTopologyInspectionResult,
            unique_vertices_linked_to_several_and_invalid_surfaces,
            DOC( BRepSurfacesTopologyInspectionResult,
                unique_vertices_linked_to_several_and_invalid_surfaces ) );
        INSPECTION_RESULT_MEMBER( surfaces_result,
            BRepSurfacesTopologyInspectionResult,
            unique_vertices_linked_to_a_line_but_is_not_on_a_surface_border,
            DOC( BRepSurfacesTopologyInspectionResult,
                unique_vertices_linked_to_a_line_but_is_not_on_a_surface_border ) );
        INSPECTION_RESULT_MEMBER( surfaces_result,
            BRepSurfacesTopologyInspectionResult,
            surface_polygons_with_wrong_component_facets_around,
            DOC( BRepSurfacesTopologyInspectionResult,
                surface_polygons_with_wrong_component_facets_around ) );

        auto blocks_result =
            define_inspection_result< BRepBlocksTopologyInspectionResult >(
                module, "BRepBlocksTopologyInspectionResult",
                DOC( BRepBlocksTopologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( blocks_result,
            BRepBlocksTopologyInspectionResult, some_blocks_not_meshed,
            DOC( BRepBlocksTopologyInspectionResult, some_blocks_not_meshed ) );
        INSPECTION_RESULT_MEMBER( blocks_result,
            BRepBlocksTopologyInspectionResult, wrong_block_boundary_surface,
            DOC( BRepBlocksTopologyInspectionResult,
                wrong_block_boundary_surface ) );
        INSPECTION_RESULT_MEMBER( blocks_result,
            BRepBlocksTopologyInspectionResult,
            blocks_not_linked_to_a_unique_vertex,
            DOC( BRepBlocksTopologyInspectionResult,
                blocks_not_linked_to_a_unique_vertex ) );
        INSPECTION_RESULT_MEMBER( blocks_result,
            BRepBlocksTopologyInspectionResult,
            blocks_with_not_closed_boundary_surfaces,
            DOC( BRepBlocksTopologyInspectionResult,
                blocks_with_not_closed_boundary_surfaces ) );
        INSPECTION_RESULT_MEMBER( blocks_result,
            BRepBlocksTopologyInspectionResult,
            blocks_split_by_internal_surfaces,
            DOC( BRepBlocksTopologyInspectionResult,
                blocks_split_by_internal_surfaces ) );
        INSPECTION_RESULT_MEMBER( blocks_result,
            BRepBlocksTopologyInspectionResult,
            model_boundaries_dont_form_a_closed_surface,
            DOC( BRepBlocksTopologyInspectionResult,
                model_boundaries_dont_form_a_closed_surface ) );
        INSPECTION_RESULT_MEMBER( blocks_result,
            BRepBlocksTopologyInspectionResult,
            unique_vertices_part_of_two_blocks_and_no_boundary_surface,
            DOC( BRepBlocksTopologyInspectionResult,
                unique_vertices_part_of_two_blocks_and_no_boundary_surface ) );
        INSPECTION_RESULT_MEMBER( blocks_result,
            BRepBlocksTopologyInspectionResult,
            unique_vertices_with_incorrect_block_cmvs_count,
            DOC( BRepBlocksTopologyInspectionResult,
                unique_vertices_with_incorrect_block_cmvs_count ) );
        INSPECTION_RESULT_MEMBER( blocks_result,
            BRepBlocksTopologyInspectionResult,
            unique_vertices_linked_to_surface_with_wrong_relationship_to_blocks,
            DOC( BRepBlocksTopologyInspectionResult,
                unique_vertices_linked_to_surface_with_wrong_relationship_to_blocks ) );
        INSPECTION_RESULT_MEMBER( blocks_result,
            BRepBlocksTopologyInspectionResult,
            unique_vertices_linked_to_a_single_and_invalid_surface,
            DOC( BRepBlocksTopologyInspectionResult,
                unique_vertices_linked_to_a_single_and_invalid_surface ) );
        INSPECTION_RESULT_MEMBER( blocks_result,
            BRepBlocksTopologyInspectionResult,
            unique_vertex_linked_to_multiple_invalid_surfaces,
            DOC( BRepBlocksTopologyInspectionResult,
                unique_vertex_linked_to_multiple_invalid_surfaces ) );

        auto topology_result =
            define_inspection_result< BRepTopologyInspectionResult >( module,
                "BRepTopologyInspectionResult",
                DOC( BRepTopologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( topology_result, BRepTopologyInspectionResult,
            corners, DOC( BRepTopologyInspectionResult, corners ) );
        INSPECTION_RESULT_MEMBER( topology_result, BRepTopologyInspectionResult,
            lines, DOC( BRepTopologyInspectionResult, lines ) );
        INSPECTION_RESULT_MEMBER( topology_result, BRepTopologyInspectionResult,
            surfaces, DOC( BRepTopologyInspectionResult, surfaces ) );
        INSPECTION_RESULT_MEMBER( topology_result, BRepTopologyInspectionResult,
            blocks, DOC( BRepTopologyInspectionResult, blocks ) );
        INSPECTION_RESULT_MEMBER( topology_result, BRepTopologyInspectionResult,
            unique_vertices_not_linked_to_any_component,
            DOC( BRepTopologyInspectionResult,
                unique_vertices_not_linked_to_any_component ) );
        INSPECTION_RESULT_MEMBER( topology_result, BRepTopologyInspectionResult,
            unique_vertices_linked_to_inexistant_cmv,
            DOC( BRepTopologyInspectionResult,
                unique_vertices_linked_to_inexistant_cmv ) );
        INSPECTION_RESULT_MEMBER( topology_result, BRepTopologyInspectionResult,
            unique_vertices_nonbijectively_linked_to_cmv,
            DOC( BRepTopologyInspectionResult,
                unique_vertices_nonbijectively_linked_to_cmv ) );

        pybind11::class_< BRepCornersTopology >( module, "BRepCornersTopology",
            pybind11::dynamic_attr(), DOC( BRepCornersTopology ) )
            .def( pybind11::init< const BRep& >(), pybind11::arg( "brep" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(),
                DOC( BRepCornersTopology,
                    BRepCornersTopology ) ". The inspector keeps the BRep "
                                          "alive" )
            .def( "inspect_corners_topology",
                &BRepCornersTopology::inspect_corners_topology, ReleaseGil(),
                DOC( BRepCornersTopology, inspect_corners_topology ) )
            .def( "brep_corner_topology_is_valid",
                checked_unique_vertex< BRepCornersTopology >(
                    "brep_corner_topology_is_valid",
                    &BRepCornersTopology::brep_corner_topology_is_valid ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepCornersTopology, brep_corner_topology_is_valid ) )
            .def( "corner_is_meshed",
                checked_component< BRepCornersTopology >( "corner_is_meshed",
                    &BRepCornersTopology::corner_is_meshed ),
                pybind11::arg( "corner" ),
                DOC( BRepCornersTopology, corner_is_meshed )
                    INSPECTED_COMPONENT_REMARK( "Corner" ) )
            .def( "corner_vertices_are_associated_to_unique_vertices",
                checked_component< BRepCornersTopology >(
                    "corner_vertices_are_associated_to_unique_vertices",
                    &BRepCornersTopology::
                        corner_vertices_are_associated_to_unique_vertices ),
                pybind11::arg( "corner" ),
                DOC( BRepCornersTopology,
                    corner_vertices_are_associated_to_unique_vertices )
                    INSPECTED_COMPONENT_REMARK( "Corner" ) )
            .def( "unique_vertex_has_multiple_corners",
                checked_unique_vertex< BRepCornersTopology >(
                    "unique_vertex_has_multiple_corners",
                    &BRepCornersTopology::unique_vertex_has_multiple_corners ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepCornersTopology, unique_vertex_has_multiple_corners ) )
            .def( "corner_is_multiply_embedded",
                checked_unique_vertex< BRepCornersTopology >(
                    "corner_is_multiply_embedded",
                    &BRepCornersTopology::corner_is_multiply_embedded ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepCornersTopology, corner_is_multiply_embedded ) )
            .def( "corner_is_not_internal_nor_boundary",
                checked_unique_vertex< BRepCornersTopology >(
                    "corner_is_not_internal_nor_boundary",
                    &BRepCornersTopology::corner_is_not_internal_nor_boundary ),
                pybind11::arg( "unique_vertex_index" ),
                DOC(
                    BRepCornersTopology, corner_is_not_internal_nor_boundary ) )
            .def( "corner_is_part_of_line_but_not_boundary",
                checked_unique_vertex< BRepCornersTopology >(
                    "corner_is_part_of_line_but_not_boundary",
                    &BRepCornersTopology::
                        corner_is_part_of_line_but_not_boundary ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepCornersTopology,
                    corner_is_part_of_line_but_not_boundary ) );

        pybind11::class_< BRepLinesTopology >( module, "BRepLinesTopology",
            pybind11::dynamic_attr(), DOC( BRepLinesTopology ) )
            .def( pybind11::init< const BRep& >(), pybind11::arg( "brep" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(),
                DOC( BRepLinesTopology,
                    BRepLinesTopology ) ". The inspector keeps the BRep alive" )
            .def( "inspect_lines_topology",
                &BRepLinesTopology::inspect_lines_topology, ReleaseGil(),
                DOC( BRepLinesTopology, inspect_lines_topology ) )
            .def( "brep_lines_topology_is_valid",
                checked_unique_vertex< BRepLinesTopology >(
                    "brep_lines_topology_is_valid",
                    &BRepLinesTopology::brep_lines_topology_is_valid ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepLinesTopology, brep_lines_topology_is_valid ) )
            .def( "line_is_meshed",
                checked_component< BRepLinesTopology >(
                    "line_is_meshed", &BRepLinesTopology::line_is_meshed ),
                pybind11::arg( "line" ),
                DOC( BRepLinesTopology, line_is_meshed )
                    INSPECTED_COMPONENT_REMARK( "Line" ) )
            .def( "line_vertices_are_associated_to_unique_vertices",
                checked_component< BRepLinesTopology >(
                    "line_vertices_are_associated_to_unique_vertices",
                    &BRepLinesTopology::
                        line_vertices_are_associated_to_unique_vertices ),
                pybind11::arg( "line" ),
                DOC( BRepLinesTopology,
                    line_vertices_are_associated_to_unique_vertices )
                    INSPECTED_COMPONENT_REMARK( "Line" ) )
            .def( "vertex_is_part_of_line_with_wrong_relationships_to_surface",
                checked_unique_vertex< BRepLinesTopology >(
                    "vertex_is_part_of_line_with_wrong_relationships_to_"
                    "surface",
                    &BRepLinesTopology::
                        vertex_is_part_of_line_with_wrong_relationships_to_surface ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepLinesTopology,
                    vertex_is_part_of_line_with_wrong_relationships_to_surface ) )
            .def( "vertex_is_part_of_invalid_embedded_line",
                checked_unique_vertex< BRepLinesTopology >(
                    "vertex_is_part_of_invalid_embedded_line",
                    &BRepLinesTopology::
                        vertex_is_part_of_invalid_embedded_line ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepLinesTopology,
                    vertex_is_part_of_invalid_embedded_line ) )
            .def( "vertex_is_part_of_invalid_single_line",
                checked_unique_vertex< BRepLinesTopology >(
                    "vertex_is_part_of_invalid_single_line",
                    &BRepLinesTopology::vertex_is_part_of_invalid_single_line ),
                pybind11::arg( "unique_vertex_index" ),
                DOC(
                    BRepLinesTopology, vertex_is_part_of_invalid_single_line ) )
            .def( "vertex_has_lines_but_is_not_a_corner",
                checked_unique_vertex< BRepLinesTopology >(
                    "vertex_has_lines_but_is_not_a_corner",
                    &BRepLinesTopology::vertex_has_lines_but_is_not_a_corner ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepLinesTopology, vertex_has_lines_but_is_not_a_corner ) )
            .def(
                "line_edge_has_wrong_component_edges_around",
                []( TypedObject< BRepLinesTopology > self, const Line3D& line,
                    index_t edge_index ) {
                    check_inspected_component(
                        "line_edge_has_wrong_component_edges_around", self,
                        line.component_id() );
                    check_index( "line_edge_has_wrong_component_edges_around",
                        "edge", edge_index, line.mesh().nb_edges() );
                    const auto& inspector =
                        self.cast< const BRepLinesTopology& >();
                    const pybind11::gil_scoped_release release;
                    return inspector.line_edge_has_wrong_component_edges_around(
                        line, edge_index );
                },
                pybind11::arg( "line" ), pybind11::arg( "edge_index" ),
                DOC( BRepLinesTopology,
                    line_edge_has_wrong_component_edges_around )
                    INSPECTED_COMPONENT_REMARK( "Line" ) );

        pybind11::class_< BRepSurfacesTopology >( module,
            "BRepSurfacesTopology", pybind11::dynamic_attr(),
            DOC( BRepSurfacesTopology ) )
            .def( pybind11::init< const BRep& >(), pybind11::arg( "brep" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(),
                DOC( BRepSurfacesTopology,
                    BRepSurfacesTopology ) ". The inspector keeps the BRep "
                                           "alive" )
            .def( "inspect_surfaces_topology",
                &BRepSurfacesTopology::inspect_surfaces_topology, ReleaseGil(),
                DOC( BRepSurfacesTopology, inspect_surfaces_topology ) )
            .def( "brep_surfaces_topology_is_valid",
                checked_unique_vertex< BRepSurfacesTopology >(
                    "brep_surfaces_topology_is_valid",
                    &BRepSurfacesTopology::brep_surfaces_topology_is_valid ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepSurfacesTopology, brep_surfaces_topology_is_valid ) )
            .def( "surface_is_meshed",
                checked_component< BRepSurfacesTopology >( "surface_is_meshed",
                    &BRepSurfacesTopology::surface_is_meshed ),
                pybind11::arg( "surface" ),
                DOC( BRepSurfacesTopology, surface_is_meshed )
                    INSPECTED_COMPONENT_REMARK( "Surface" ) )
            .def( "surface_vertices_are_associated_to_unique_vertices",
                checked_component< BRepSurfacesTopology >(
                    "surface_vertices_are_associated_to_unique_vertices",
                    &BRepSurfacesTopology::
                        surface_vertices_are_associated_to_unique_vertices ),
                pybind11::arg( "surface" ),
                DOC( BRepSurfacesTopology,
                    surface_vertices_are_associated_to_unique_vertices )
                    INSPECTED_COMPONENT_REMARK( "Surface" ) )
            .def( "vertex_is_part_of_invalid_embedded_surface",
                checked_unique_vertex< BRepSurfacesTopology >(
                    "vertex_is_part_of_invalid_embedded_surface",
                    &BRepSurfacesTopology::
                        vertex_is_part_of_invalid_embedded_surface ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepSurfacesTopology,
                    vertex_is_part_of_invalid_embedded_surface ) )
            .def( "vertex_is_part_of_invalid_multiple_surfaces",
                checked_unique_vertex< BRepSurfacesTopology >(
                    "vertex_is_part_of_invalid_multiple_surfaces",
                    &BRepSurfacesTopology::
                        vertex_is_part_of_invalid_multiple_surfaces ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepSurfacesTopology,
                    vertex_is_part_of_invalid_multiple_surfaces ) )
            .def( "vertex_is_part_of_line_and_not_on_surface_border",
                checked_unique_vertex< BRepSurfacesTopology >(
                    "vertex_is_part_of_line_and_not_on_surface_border",
                    &BRepSurfacesTopology::
                        vertex_is_part_of_line_and_not_on_surface_border ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepSurfacesTopology,
                    vertex_is_part_of_line_and_not_on_surface_border ) )
            .def(
                "surface_facet_has_wrong_component_facets_around",
                []( TypedObject< BRepSurfacesTopology > self,
                    const Surface3D& surface, index_t facet_index ) {
                    check_inspected_component(
                        "surface_facet_has_wrong_component_facets_around", self,
                        surface.component_id() );
                    check_index(
                        "surface_facet_has_wrong_component_facets_around",
                        "polygon", facet_index, surface.mesh().nb_polygons() );
                    const auto& inspector =
                        self.cast< const BRepSurfacesTopology& >();
                    const pybind11::gil_scoped_release release;
                    return inspector
                        .surface_facet_has_wrong_component_facets_around(
                            surface, facet_index );
                },
                pybind11::arg( "surface" ), pybind11::arg( "facet_index" ),
                DOC( BRepSurfacesTopology,
                    surface_facet_has_wrong_component_facets_around )
                    INSPECTED_COMPONENT_REMARK( "Surface" ) );

        pybind11::class_< BRepBlocksTopology >( module, "BRepBlocksTopology",
            pybind11::dynamic_attr(), DOC( BRepBlocksTopology ) )
            .def( pybind11::init< const BRep& >(), pybind11::arg( "brep" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(),
                DOC( BRepBlocksTopology,
                    BRepBlocksTopology ) ". The inspector keeps the BRep "
                                         "alive" )
            .def( "inspect_blocks", &BRepBlocksTopology::inspect_blocks,
                ReleaseGil(), DOC( BRepBlocksTopology, inspect_blocks ) )
            .def( "brep_blocks_topology_is_valid",
                checked_unique_vertex< BRepBlocksTopology >(
                    "brep_blocks_topology_is_valid",
                    &BRepBlocksTopology::brep_blocks_topology_is_valid ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepBlocksTopology, brep_blocks_topology_is_valid ) )
            .def( "block_is_meshed",
                checked_component< BRepBlocksTopology >(
                    "block_is_meshed", &BRepBlocksTopology::block_is_meshed ),
                pybind11::arg( "block" ),
                DOC( BRepBlocksTopology, block_is_meshed )
                    INSPECTED_COMPONENT_REMARK( "Block" ) )
            .def( "block_vertices_are_associated_to_unique_vertices",
                checked_component< BRepBlocksTopology >(
                    "block_vertices_are_associated_to_unique_vertices",
                    &BRepBlocksTopology::
                        block_vertices_are_associated_to_unique_vertices ),
                pybind11::arg( "block" ),
                DOC( BRepBlocksTopology,
                    block_vertices_are_associated_to_unique_vertices )
                    INSPECTED_COMPONENT_REMARK( "Block" ) )
            .def( "unique_vertex_is_part_of_two_blocks_and_no_boundary_surface",
                checked_unique_vertex< BRepBlocksTopology >(
                    "unique_vertex_is_part_of_two_blocks_and_no_boundary_"
                    "surface",
                    &BRepBlocksTopology::
                        unique_vertex_is_part_of_two_blocks_and_no_boundary_surface ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepBlocksTopology,
                    unique_vertex_is_part_of_two_blocks_and_no_boundary_surface ) )
            .def( "unique_vertex_block_cmvs_count_is_incorrect",
                checked_unique_vertex< BRepBlocksTopology >(
                    "unique_vertex_block_cmvs_count_is_incorrect",
                    &BRepBlocksTopology::
                        unique_vertex_block_cmvs_count_is_incorrect ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepBlocksTopology,
                    unique_vertex_block_cmvs_count_is_incorrect ) )
            .def( "vertex_is_part_of_surface_with_wrong_relationships_to_block",
                checked_unique_vertex< BRepBlocksTopology >(
                    "vertex_is_part_of_surface_with_wrong_relationships_to_"
                    "block",
                    &BRepBlocksTopology::
                        vertex_is_part_of_surface_with_wrong_relationships_to_block ),
                pybind11::arg( "unique_vertex_index" ),
                pybind11::arg( "not_boundary_surfaces" ),
                pybind11::arg( "dangling_surfaces" ),
                DOC( BRepBlocksTopology,
                    vertex_is_part_of_surface_with_wrong_relationships_to_block ) )
            .def( "vertex_is_part_of_invalid_single_surface",
                checked_unique_vertex< BRepBlocksTopology >(
                    "vertex_is_part_of_invalid_single_surface",
                    &BRepBlocksTopology::
                        vertex_is_part_of_invalid_single_surface ),
                pybind11::arg( "unique_vertex_index" ),
                pybind11::arg( "not_boundary_surfaces" ),
                DOC( BRepBlocksTopology,
                    vertex_is_part_of_invalid_single_surface ) )
            .def( "vertex_is_part_of_invalid_multiple_surfaces",
                checked_unique_vertex< BRepBlocksTopology >(
                    "vertex_is_part_of_invalid_multiple_surfaces",
                    &BRepBlocksTopology::
                        vertex_is_part_of_invalid_multiple_surfaces ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( BRepBlocksTopology,
                    vertex_is_part_of_invalid_multiple_surfaces ) )
            .def( "block_boundary_free_lines",
                checked_component< BRepBlocksTopology >(
                    "block_boundary_free_lines",
                    &BRepBlocksTopology::block_boundary_free_lines ),
                pybind11::arg( "block" ),
                DOC( BRepBlocksTopology, block_boundary_free_lines )
                    INSPECTED_COMPONENT_REMARK( "Block" ) )
            .def( "block_boundaries_are_closed",
                checked_component< BRepBlocksTopology >(
                    "block_boundaries_are_closed",
                    &BRepBlocksTopology::block_boundaries_are_closed ),
                pybind11::arg( "block" ),
                DOC( BRepBlocksTopology, block_boundaries_are_closed )
                    INSPECTED_COMPONENT_REMARK( "Block" ) )
            .def( "model_boundaries_free_lines",
                &BRepBlocksTopology::model_boundaries_free_lines, ReleaseGil(),
                DOC( BRepBlocksTopology, model_boundaries_free_lines ) )
            .def( "model_boundaries_are_closed",
                &BRepBlocksTopology::model_boundaries_are_closed, ReleaseGil(),
                DOC( BRepBlocksTopology, model_boundaries_are_closed ) );

        pybind11::class_< BRepTopologyInspector, BRepCornersTopology,
            BRepLinesTopology, BRepSurfacesTopology, BRepBlocksTopology >(
            module, "BRepTopologyInspector", pybind11::dynamic_attr(),
            DOC( BRepTopologyInspector ) )
            .def( pybind11::init< const BRep& >(), pybind11::arg( "brep" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(),
                DOC( BRepTopologyInspector,
                    BRepTopologyInspector ) ". The inspector keeps the BRep "
                                            "alive" )
            .def( "brep_topology_is_valid",
                &BRepTopologyInspector::brep_topology_is_valid, ReleaseGil(),
                DOC( BRepTopologyInspector, brep_topology_is_valid ) )
            .def( "brep_unique_vertices_are_bijectively_linked_to_an_existing_"
                  "component_vertex",
                &BRepTopologyInspector::
                    brep_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex,
                ReleaseGil(),
                DOC( BRepTopologyInspector,
                    brep_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex ) )
            .def( "inspect_brep_topology",
                &BRepTopologyInspector::inspect_brep_topology, ReleaseGil(),
                DOC( BRepTopologyInspector, inspect_brep_topology ) );
    }
} // namespace geode
