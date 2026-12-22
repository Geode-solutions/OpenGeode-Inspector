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

#include <absl/container/flat_hash_map.h>

#include <geode/basic/pimpl.hpp>
#include <geode/basic/uuid.hpp>

#include <geode/mesh/core/surface_mesh.hpp>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    class Section;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the adjacencies in the meshes of the Surfaces
     * of a Section
     */
    struct
        opengeode_inspector_inspection_api SectionMeshesAdjacencyInspectionResult
    {
        /*!
         * InspectionIssuesMap: the polygon edges with a wrong adjacency, by
         * Surface
         */
        InspectionIssuesMap< PolygonEdge >
            surfaces_edges_with_wrong_adjacencies{
                "polygon edges adjacencies"
            };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };
    /*!
     * Inspection of the adjacencies between the polygons of the meshes of the
     * Surfaces of a Section
     */
    class opengeode_inspector_inspection_api SectionComponentMeshesAdjacency
    {
        OPENGEODE_DISABLE_COPY( SectionComponentMeshesAdjacency );

    public:
        /*!
         * Create the inspector of the adjacencies of the meshes of this Section
         */
        explicit SectionComponentMeshesAdjacency( const Section& model );

        ~SectionComponentMeshesAdjacency();

        /*!
         * Return the SectionMeshesAdjacencyInspectionResult for the active
         * Surfaces: the wrong adjacencies of their meshes (as
         * SurfaceMeshAdjacency finds them) and the polygon edges on the border
         * of a Surface that are not part of a Line of the model
         */
        [[nodiscard]] SectionMeshesAdjacencyInspectionResult
            inspect_section_meshes_adjacencies() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode