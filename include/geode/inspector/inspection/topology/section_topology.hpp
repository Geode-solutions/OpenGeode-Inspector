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

#include <geode/basic/pimpl.hpp>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>
#include <geode/inspector/inspection/topology/section_corners_topology.hpp>
#include <geode/inspector/inspection/topology/section_lines_topology.hpp>
#include <geode/inspector/inspection/topology/section_surfaces_topology.hpp>

namespace geode
{
    class Section;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the topology of a Section: one result per
     * type of component, and the issues of the links between the unique
     * vertices and the component mesh vertices
     */
    struct opengeode_inspector_inspection_api SectionTopologyInspectionResult
    {
        /*!
         * SectionCornersTopologyInspectionResult: the topology of the Corners
         */
        SectionCornersTopologyInspectionResult corners;
        /*!
         * SectionLinesTopologyInspectionResult: the topology of the Lines
         */
        SectionLinesTopologyInspectionResult lines;
        /*!
         * SectionSurfacesTopologyInspectionResult: the topology of the Surfaces
         */
        SectionSurfacesTopologyInspectionResult surfaces;
        /*!
         * InspectionIssues: the unique vertices not linked to any component
         * mesh vertex
         */
        InspectionIssues< index_t > unique_vertices_not_linked_to_any_component{
            "unique vertices not linked to Component"
        };
        /*!
         * InspectionIssues: the unique vertices linked to a component mesh
         * vertex that does not exist
         */
        InspectionIssues< index_t > unique_vertices_linked_to_inexistant_cmv{
            "unique vertices linked to inexistant Component mesh vertex"
        };
        /*!
         * InspectionIssues: the unique vertices linked to a component mesh
         * vertex that is linked to another unique vertex
         */
        InspectionIssues< index_t >
            unique_vertices_nonbijectively_linked_to_cmv{
                "unique vertices with non-bijective links to "
                "Component mesh vertex"
            };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the topology of a Section through its unique vertices. It
     * also has the methods of the inspectors of the Corners, Lines and Surfaces
     */
    class opengeode_inspector_inspection_api SectionTopologyInspector
        : public SectionCornersTopology,
          public SectionLinesTopology,
          public SectionSurfacesTopology
    {
        OPENGEODE_DISABLE_COPY( SectionTopologyInspector );

    public:
        /*!
         * Create the topology inspector of this Section
         */
        explicit SectionTopologyInspector( const Section& section );
        ~SectionTopologyInspector();

        /*!
         * Return true if the Section is topologically valid through its unique
         * vertices: it has unique vertices, the meshed components are linked to
         * unique vertices, the unique vertices are bijectively linked to
         * existing component mesh vertices, and the unique vertices are valid
         * Corners, Lines and Surfaces vertices. The components that are not
         * meshed do not make the Section invalid
         */
        [[nodiscard]] bool section_topology_is_valid() const;

        /*!
         * Return true if every unique vertex is linked to at least one
         * component mesh vertex, these vertices exist, and each one in an
         * active component is linked back to the same unique vertex
         */
        [[nodiscard]] bool
            section_unique_vertices_are_bijectively_linked_to_an_existing_component_vertex()
                const;

        /*!
         * Return the SectionTopologyInspectionResult. When a unique vertex is
         * linked to a vertex beyond the mesh of its component, a warning is
         * logged and only the issues of the links between unique vertices and
         * component mesh vertices are listed (the inspections of the components
         * are skipped)
         */
        [[nodiscard]] SectionTopologyInspectionResult
            inspect_section_topology() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode