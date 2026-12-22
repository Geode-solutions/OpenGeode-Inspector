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

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/criterion/branching/wire_meshes_branching.hpp>
#include <geode/inspector/inspection/criterion/colocation/component_meshes_colocation.hpp>
#include <geode/inspector/inspection/criterion/colocation/unique_vertices_colocation.hpp>
#include <geode/inspector/inspection/criterion/degeneration/wire_meshes_degeneration.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    /*!
     * Result of the inspection of the meshes of a Wire: one result per
     * criterion
     */
    struct opengeode_inspector_inspection_api WireMeshesInspectionResult
    {
        /*!
         * UniqueVerticesInspectionResult: the colocation of the unique vertices
         */
        UniqueVerticesInspectionResult unique_vertices_colocation;
        /*!
         * MeshesColocationInspectionResult: the colocated vertices of the
         * component meshes
         */
        MeshesColocationInspectionResult meshes_colocation;
        /*!
         * WireMeshesDegenerationInspectionResult: the degenerated edges of the
         * component meshes
         */
        WireMeshesDegenerationInspectionResult meshes_degenerations;
        /*!
         * WireMeshesBranchingInspectionResult: the branching vertices of the
         * Line meshes
         */
        WireMeshesBranchingInspectionResult meshes_branching;

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the meshes of a Wire: the unique vertices colocation, and
     * the colocation, degeneration and branching of the component meshes. It
     * also has the methods of each of these inspectors
     */
    class opengeode_inspector_inspection_api WireMeshesInspector
        : public WireUniqueVerticesColocation,
          public WireComponentMeshesColocation,
          public WireComponentMeshesDegeneration,
          public WireComponentMeshesBranching
    {
        OPENGEODE_DISABLE_COPY( WireMeshesInspector );

    public:
        /*!
         * Create the inspector of the meshes of this Wire
         */
        explicit WireMeshesInspector( const Wire& wire );

        /*!
         * Return the WireMeshesInspectionResult: the result of every inspection
         * of the meshes of the Wire
         */
        [[nodiscard]] WireMeshesInspectionResult inspect_wire_meshes() const;
    };
} // namespace geode
