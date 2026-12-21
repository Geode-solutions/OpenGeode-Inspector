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

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    class Wire;
    class Section;
    class BRep;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the colocated vertices in the meshes of the
     * components of a model
     */
    struct opengeode_inspector_inspection_api MeshesColocationInspectionResult
    {
        /*!
         * InspectionIssuesMap: the groups of colocated vertices (lists of
         * vertex indices), by component
         */
        InspectionIssuesMap< std::vector< index_t > > colocated_points_groups{
            "colocated points"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the colocated vertices in the meshes of the active Lines,
     * Surfaces and Blocks of a model: BRep, Section (no Block) or Wire (Lines
     * only)
     */
    template < typename Model >
    class ComponentMeshesColocation
    {
        OPENGEODE_DISABLE_COPY( ComponentMeshesColocation );

    public:
        /*!
         * Create the inspector of the colocated vertices of the meshes of
         * this model
         */
        explicit ComponentMeshesColocation( const Model& model );

        ~ComponentMeshesColocation();

        /*!
         * Return the MeshesColocationInspectionResult: for each component, the
         * groups of colocated vertices of its mesh (as the colocation
         * inspectors of the meshes find them), where the vertices linked to the
         * same unique vertex count as one: a vertex linked to the same unique
         * vertex as another vertex of its group is not reported, and a group
         * left with one vertex is dropped
         */
        [[nodiscard]] MeshesColocationInspectionResult
            inspect_meshes_point_colocations() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };

    using WireComponentMeshesColocation = ComponentMeshesColocation< Wire >;
    using SectionComponentMeshesColocation =
        ComponentMeshesColocation< Section >;
    using BRepComponentMeshesColocation = ComponentMeshesColocation< BRep >;
} // namespace geode