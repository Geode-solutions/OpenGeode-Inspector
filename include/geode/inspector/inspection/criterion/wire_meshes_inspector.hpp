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
    struct opengeode_inspector_inspection_api WireMeshesInspectionResult
    {
        UniqueVerticesInspectionResult unique_vertices_colocation;
        MeshesColocationInspectionResult meshes_colocation;
        WireMeshesDegenerationInspectionResult meshes_degenerations;
        WireMeshesBranchingInspectionResult meshes_branching;

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Class for inspecting the meshes of a Wire model
     * @extends WireUniqueVerticesColocation
     * @extends WireComponentMeshesColocation
     * @extends WireComponentMeshesDegeneration
     * @extends WireComponentMeshesBranching
     */
    class opengeode_inspector_inspection_api WireMeshesInspector
        : public WireUniqueVerticesColocation,
          public WireComponentMeshesColocation,
          public WireComponentMeshesDegeneration,
          public WireComponentMeshesBranching
    {
        OPENGEODE_DISABLE_COPY( WireMeshesInspector );

    public:
        explicit WireMeshesInspector( const Wire& wire );

        [[nodiscard]] WireMeshesInspectionResult inspect_wire_meshes() const;
    };
} // namespace geode
