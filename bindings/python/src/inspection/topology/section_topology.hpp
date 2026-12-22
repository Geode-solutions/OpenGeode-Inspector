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

#include <geode/model/representation/core/section.hpp>

#include <geode/inspector/inspection/topology/section_topology.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_section_topology_inspector( pybind11::module& module )
    {
        auto corners_result =
            define_inspection_result< SectionCornersTopologyInspectionResult >(
                module, "SectionCornersTopologyInspectionResult",
                DOC( SectionCornersTopologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            SectionCornersTopologyInspectionResult, corners_not_meshed,
            DOC( SectionCornersTopologyInspectionResult, corners_not_meshed ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            SectionCornersTopologyInspectionResult,
            corners_not_linked_to_a_unique_vertex,
            DOC( SectionCornersTopologyInspectionResult,
                corners_not_linked_to_a_unique_vertex ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            SectionCornersTopologyInspectionResult,
            unique_vertices_linked_to_multiple_corners,
            DOC( SectionCornersTopologyInspectionResult,
                unique_vertices_linked_to_multiple_corners ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            SectionCornersTopologyInspectionResult,
            unique_vertices_linked_to_multiple_internals_corner,
            DOC( SectionCornersTopologyInspectionResult,
                unique_vertices_linked_to_multiple_internals_corner ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            SectionCornersTopologyInspectionResult,
            unique_vertices_linked_to_not_internal_nor_boundary_corner,
            DOC( SectionCornersTopologyInspectionResult,
                unique_vertices_linked_to_not_internal_nor_boundary_corner ) );
        INSPECTION_RESULT_MEMBER( corners_result,
            SectionCornersTopologyInspectionResult,
            unique_vertices_linked_to_not_boundary_line_corner,
            DOC( SectionCornersTopologyInspectionResult,
                unique_vertices_linked_to_not_boundary_line_corner ) );

        auto lines_result =
            define_inspection_result< SectionLinesTopologyInspectionResult >(
                module, "SectionLinesTopologyInspectionResult",
                DOC( SectionLinesTopologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            SectionLinesTopologyInspectionResult, lines_not_meshed,
            DOC( SectionLinesTopologyInspectionResult, lines_not_meshed ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            SectionLinesTopologyInspectionResult,
            lines_not_linked_to_a_unique_vertex,
            DOC( SectionLinesTopologyInspectionResult,
                lines_not_linked_to_a_unique_vertex ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            SectionLinesTopologyInspectionResult,
            unique_vertices_linked_to_line_with_wrong_relationship_to_surface,
            DOC( SectionLinesTopologyInspectionResult,
                unique_vertices_linked_to_line_with_wrong_relationship_to_surface ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            SectionLinesTopologyInspectionResult,
            unique_vertices_linked_to_a_line_with_invalid_embeddings,
            DOC( SectionLinesTopologyInspectionResult,
                unique_vertices_linked_to_a_line_with_invalid_embeddings ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            SectionLinesTopologyInspectionResult,
            unique_vertices_linked_to_a_single_and_invalid_line,
            DOC( SectionLinesTopologyInspectionResult,
                unique_vertices_linked_to_a_single_and_invalid_line ) );
        INSPECTION_RESULT_MEMBER( lines_result,
            SectionLinesTopologyInspectionResult,
            unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner,
            DOC( SectionLinesTopologyInspectionResult,
                unique_vertices_linked_to_several_lines_but_not_linked_to_a_corner ) );

        auto surfaces_result =
            define_inspection_result< SectionSurfacesTopologyInspectionResult >(
                module, "SectionSurfacesTopologyInspectionResult",
                DOC( SectionSurfacesTopologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( surfaces_result,
            SectionSurfacesTopologyInspectionResult, surfaces_not_meshed,
            DOC( SectionSurfacesTopologyInspectionResult,
                surfaces_not_meshed ) );
        INSPECTION_RESULT_MEMBER( surfaces_result,
            SectionSurfacesTopologyInspectionResult,
            surfaces_not_linked_to_a_unique_vertex,
            DOC( SectionSurfacesTopologyInspectionResult,
                surfaces_not_linked_to_a_unique_vertex ) );
        INSPECTION_RESULT_MEMBER( surfaces_result,
            SectionSurfacesTopologyInspectionResult,
            unique_vertices_linked_to_a_surface_with_invalid_embbedings,
            DOC( SectionSurfacesTopologyInspectionResult,
                unique_vertices_linked_to_a_surface_with_invalid_embbedings ) );
        INSPECTION_RESULT_MEMBER( surfaces_result,
            SectionSurfacesTopologyInspectionResult,
            unique_vertices_linked_to_a_line_but_is_not_on_a_surface_border,
            DOC( SectionSurfacesTopologyInspectionResult,
                unique_vertices_linked_to_a_line_but_is_not_on_a_surface_border ) );

        auto topology_result =
            define_inspection_result< SectionTopologyInspectionResult >( module,
                "SectionTopologyInspectionResult",
                DOC( SectionTopologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( topology_result,
            SectionTopologyInspectionResult, corners,
            DOC( SectionTopologyInspectionResult, corners ) );
        INSPECTION_RESULT_MEMBER( topology_result,
            SectionTopologyInspectionResult, lines,
            DOC( SectionTopologyInspectionResult, lines ) );
        INSPECTION_RESULT_MEMBER( topology_result,
            SectionTopologyInspectionResult, surfaces,
            DOC( SectionTopologyInspectionResult, surfaces ) );
        INSPECTION_RESULT_MEMBER( topology_result,
            SectionTopologyInspectionResult,
            unique_vertices_not_linked_to_any_component,
            DOC( SectionTopologyInspectionResult,
                unique_vertices_not_linked_to_any_component ) );
        INSPECTION_RESULT_MEMBER( topology_result,
            SectionTopologyInspectionResult,
            unique_vertices_linked_to_inexistant_cmv,
            DOC( SectionTopologyInspectionResult,
                unique_vertices_linked_to_inexistant_cmv ) );
        INSPECTION_RESULT_MEMBER( topology_result,
            SectionTopologyInspectionResult,
            unique_vertices_nonbijectively_linked_to_cmv,
            DOC( SectionTopologyInspectionResult,
                unique_vertices_nonbijectively_linked_to_cmv ) );

        pybind11::class_< SectionCornersTopology >( module,
            "SectionCornersTopology", pybind11::dynamic_attr(),
            DOC( SectionCornersTopology ) )
            .def( pybind11::init< const Section& >(),
                pybind11::arg( "section" ), pybind11::keep_alive< 1, 2 >(),
                remember_model(),
                DOC( SectionCornersTopology,
                    SectionCornersTopology ) ". The inspector keeps the "
                                             "Section alive" )
            .def( "inspect_corners_topology",
                &SectionCornersTopology::inspect_corners_topology, ReleaseGil(),
                DOC( SectionCornersTopology, inspect_corners_topology ) )
            .def( "section_corner_topology_is_valid",
                checked_unique_vertex< SectionCornersTopology >(
                    "section_corner_topology_is_valid",
                    &SectionCornersTopology::section_corner_topology_is_valid ),
                pybind11::arg( "unique_vertex_index" ),
                DOC(
                    SectionCornersTopology, section_corner_topology_is_valid ) )
            .def( "corner_is_meshed",
                checked_component< SectionCornersTopology >( "corner_is_meshed",
                    &SectionCornersTopology::corner_is_meshed ),
                pybind11::arg( "corner" ),
                DOC( SectionCornersTopology, corner_is_meshed )
                    INSPECTED_COMPONENT_REMARK( "Corner" ) )
            .def( "corner_vertices_are_associated_to_unique_vertices",
                checked_component< SectionCornersTopology >(
                    "corner_vertices_are_associated_to_unique_vertices",
                    &SectionCornersTopology::
                        corner_vertices_are_associated_to_unique_vertices ),
                pybind11::arg( "corner" ),
                DOC( SectionCornersTopology,
                    corner_vertices_are_associated_to_unique_vertices )
                    INSPECTED_COMPONENT_REMARK( "Corner" ) )
            .def( "unique_vertex_has_multiple_corners",
                checked_unique_vertex< SectionCornersTopology >(
                    "unique_vertex_has_multiple_corners",
                    &SectionCornersTopology::
                        unique_vertex_has_multiple_corners ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( SectionCornersTopology,
                    unique_vertex_has_multiple_corners ) )
            .def( "corner_has_multiple_embeddings",
                checked_unique_vertex< SectionCornersTopology >(
                    "corner_has_multiple_embeddings",
                    &SectionCornersTopology::corner_has_multiple_embeddings ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( SectionCornersTopology, corner_has_multiple_embeddings ) )
            .def( "corner_is_not_internal_nor_boundary",
                checked_unique_vertex< SectionCornersTopology >(
                    "corner_is_not_internal_nor_boundary",
                    &SectionCornersTopology::
                        corner_is_not_internal_nor_boundary ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( SectionCornersTopology,
                    corner_is_not_internal_nor_boundary ) )
            .def( "corner_is_part_of_line_but_not_boundary",
                checked_unique_vertex< SectionCornersTopology >(
                    "corner_is_part_of_line_but_not_boundary",
                    &SectionCornersTopology::
                        corner_is_part_of_line_but_not_boundary ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( SectionCornersTopology,
                    corner_is_part_of_line_but_not_boundary ) );

        pybind11::class_< SectionLinesTopology >( module,
            "SectionLinesTopology", pybind11::dynamic_attr(),
            DOC( SectionLinesTopology ) )
            .def( pybind11::init< const Section& >(),
                pybind11::arg( "section" ), pybind11::keep_alive< 1, 2 >(),
                remember_model(),
                DOC( SectionLinesTopology,
                    SectionLinesTopology ) ". The inspector keeps the Section "
                                           "alive" )
            .def( "inspect_lines_topology",
                &SectionLinesTopology::inspect_lines_topology, ReleaseGil(),
                DOC( SectionLinesTopology, inspect_lines_topology ) )
            .def( "section_lines_topology_is_valid",
                checked_unique_vertex< SectionLinesTopology >(
                    "section_lines_topology_is_valid",
                    &SectionLinesTopology::section_lines_topology_is_valid ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( SectionLinesTopology, section_lines_topology_is_valid ) )
            .def( "line_is_meshed",
                checked_component< SectionLinesTopology >(
                    "line_is_meshed", &SectionLinesTopology::line_is_meshed ),
                pybind11::arg( "line" ),
                DOC( SectionLinesTopology, line_is_meshed )
                    INSPECTED_COMPONENT_REMARK( "Line" ) )
            .def( "line_vertices_are_associated_to_unique_vertices",
                checked_component< SectionLinesTopology >(
                    "line_vertices_are_associated_to_unique_vertices",
                    &SectionLinesTopology::
                        line_vertices_are_associated_to_unique_vertices ),
                pybind11::arg( "line" ),
                DOC( SectionLinesTopology,
                    line_vertices_are_associated_to_unique_vertices )
                    INSPECTED_COMPONENT_REMARK( "Line" ) )
            .def( "vertex_is_part_of_line_with_wrong_relationships_to_surface",
                checked_unique_vertex< SectionLinesTopology >(
                    "vertex_is_part_of_line_with_wrong_relationships_to_"
                    "surface",
                    &SectionLinesTopology::
                        vertex_is_part_of_line_with_wrong_relationships_to_surface ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( SectionLinesTopology,
                    vertex_is_part_of_line_with_wrong_relationships_to_surface ) )
            .def( "vertex_is_part_of_invalid_embedded_line",
                checked_unique_vertex< SectionLinesTopology >(
                    "vertex_is_part_of_invalid_embedded_line",
                    &SectionLinesTopology::
                        vertex_is_part_of_invalid_embedded_line ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( SectionLinesTopology,
                    vertex_is_part_of_invalid_embedded_line ) )
            .def( "vertex_is_part_of_invalid_single_line",
                checked_unique_vertex< SectionLinesTopology >(
                    "vertex_is_part_of_invalid_single_line",
                    &SectionLinesTopology::
                        vertex_is_part_of_invalid_single_line ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( SectionLinesTopology,
                    vertex_is_part_of_invalid_single_line ) )
            .def( "vertex_has_lines_but_is_not_a_corner",
                checked_unique_vertex< SectionLinesTopology >(
                    "vertex_has_lines_but_is_not_a_corner",
                    &SectionLinesTopology::
                        vertex_has_lines_but_is_not_a_corner ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( SectionLinesTopology,
                    vertex_has_lines_but_is_not_a_corner ) );

        pybind11::class_< SectionSurfacesTopology >( module,
            "SectionSurfacesTopology", pybind11::dynamic_attr(),
            DOC( SectionSurfacesTopology ) )
            .def( pybind11::init< const Section& >(),
                pybind11::arg( "section" ), pybind11::keep_alive< 1, 2 >(),
                remember_model(),
                DOC( SectionSurfacesTopology,
                    SectionSurfacesTopology ) ". The inspector keeps the "
                                              "Section alive" )
            .def( "inspect_surfaces",
                &SectionSurfacesTopology::inspect_surfaces, ReleaseGil(),
                DOC( SectionSurfacesTopology, inspect_surfaces ) )
            .def( "section_vertex_surfaces_topology_is_valid",
                checked_unique_vertex< SectionSurfacesTopology >(
                    "section_vertex_surfaces_topology_is_valid",
                    &SectionSurfacesTopology::
                        section_vertex_surfaces_topology_is_valid ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( SectionSurfacesTopology,
                    section_vertex_surfaces_topology_is_valid ) )
            .def( "surface_is_meshed",
                checked_component< SectionSurfacesTopology >(
                    "surface_is_meshed",
                    &SectionSurfacesTopology::surface_is_meshed ),
                pybind11::arg( "surface" ),
                DOC( SectionSurfacesTopology, surface_is_meshed )
                    INSPECTED_COMPONENT_REMARK( "Surface" ) )
            .def( "surface_vertices_are_associated_to_unique_vertices",
                checked_component< SectionSurfacesTopology >(
                    "surface_vertices_are_associated_to_unique_vertices",
                    &SectionSurfacesTopology::
                        surface_vertices_are_associated_to_unique_vertices ),
                pybind11::arg( "surface" ),
                DOC( SectionSurfacesTopology,
                    surface_vertices_are_associated_to_unique_vertices )
                    INSPECTED_COMPONENT_REMARK( "Surface" ) )
            .def( "vertex_is_part_of_invalid_embedded_surface",
                checked_unique_vertex< SectionSurfacesTopology >(
                    "vertex_is_part_of_invalid_embedded_surface",
                    &SectionSurfacesTopology::
                        vertex_is_part_of_invalid_embedded_surface ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( SectionSurfacesTopology,
                    vertex_is_part_of_invalid_embedded_surface ) )
            .def( "vertex_is_part_of_line_and_not_on_surface_border",
                checked_unique_vertex< SectionSurfacesTopology >(
                    "vertex_is_part_of_line_and_not_on_surface_border",
                    &SectionSurfacesTopology::
                        vertex_is_part_of_line_and_not_on_surface_border ),
                pybind11::arg( "unique_vertex_index" ),
                DOC( SectionSurfacesTopology,
                    vertex_is_part_of_line_and_not_on_surface_border ) );

        pybind11::class_< SectionTopologyInspector, SectionCornersTopology,
            SectionLinesTopology, SectionSurfacesTopology >( module,
            "SectionTopologyInspector", pybind11::dynamic_attr(),
            DOC( SectionTopologyInspector ) )
            .def( pybind11::init< const Section& >(),
                pybind11::arg( "section" ), pybind11::keep_alive< 1, 2 >(),
                remember_model(),
                DOC( SectionTopologyInspector,
                    SectionTopologyInspector ) ". The inspector keeps the "
                                               "Section alive" )
            .def( "section_topology_is_valid",
                &SectionTopologyInspector::section_topology_is_valid,
                ReleaseGil(),
                DOC( SectionTopologyInspector, section_topology_is_valid ) )
            .def( "section_unique_vertices_are_bijectively_linked_to_an_"
                  "existing_component_vertex",
                &SectionTopologyInspector::
                    section_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex,
                ReleaseGil(),
                DOC( SectionTopologyInspector,
                    section_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex ) )
            .def( "inspect_section_topology",
                &SectionTopologyInspector::inspect_section_topology,
                ReleaseGil(),
                DOC( SectionTopologyInspector, inspect_section_topology ) );
    }
} // namespace geode
