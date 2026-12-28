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
#include <geode/inspector/inspection/criterion/adjacency/brep_meshes_adjacency.hpp>
#include <geode/inspector/inspection/criterion/colocation/component_meshes_colocation.hpp>
#include <geode/inspector/inspection/criterion/colocation/unique_vertices_colocation.hpp>
#include <geode/inspector/inspection/criterion/degeneration/brep_meshes_degeneration.hpp>
#include <geode/inspector/inspection/criterion/intersections/model_intersections.hpp>
#include <geode/inspector/inspection/criterion/manifold/brep_meshes_manifold.hpp>
#include <geode/inspector/inspection/criterion/negative_elements/brep_meshes_negative_elements.hpp>
#include <geode/inspector/inspection/criterion/orientability/brep_meshes_orientability.hpp>

namespace geode
{
    /*!
     * Result of the inspection of the meshes of a BRep: one result per
     * criterion
     */
    struct opengeode_inspector_inspection_api BRepMeshesInspectionResult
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
         * BRepMeshesAdjacencyInspectionResult: the adjacencies of the component
         * meshes
         */
        BRepMeshesAdjacencyInspectionResult meshes_adjacencies;
        /*!
         * BRepMeshesDegenerationInspectionResult: the degenerated elements of
         * the component meshes
         */
        BRepMeshesDegenerationInspectionResult meshes_degenerations;
        /*!
         * ElementsIntersectionsInspectionResult: the intersections between the
         * component meshes
         */
        ElementsIntersectionsInspectionResult meshes_intersections;
        /*!
         * BRepMeshesManifoldInspectionResult: the non manifold vertices, edges
         * and facets
         */
        BRepMeshesManifoldInspectionResult meshes_non_manifolds;
        /*!
         * BRepMeshesNegativeElementsInspectionResult: the negative polyhedra of
         * the Blocks
         */
        BRepMeshesNegativeElementsInspectionResult meshes_negative_elements;
        /*!
         * BRepMeshesOrientabilityInspectionResult: the Surfaces which cannot be
         * oriented consistently
         */
        BRepMeshesOrientabilityInspectionResult meshes_orientability;

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the meshes of a BRep: the unique vertices colocation, and
     * the adjacencies, colocation, degeneration, manifold property, negative
     * elements, orientability and intersections of the component meshes. It
     * also has the methods of each of these inspectors
     */
    class opengeode_inspector_inspection_api BRepMeshesInspector
        : public BRepUniqueVerticesColocation,
          public BRepComponentMeshesAdjacency,
          public BRepComponentMeshesColocation,
          public BRepComponentMeshesDegeneration,
          public BRepComponentMeshesManifold,
          public BRepComponentMeshesNegativeElements,
          public BRepComponentMeshesOrientability,
          public BRepMeshesIntersections
    {
        OPENGEODE_DISABLE_COPY( BRepMeshesInspector );

    public:
        /*!
         * Create the inspector of the meshes of this BRep
         */
        explicit BRepMeshesInspector( const BRep& brep );

        /*!
         * Return the BRepMeshesInspectionResult: the result of every inspection
         * of the meshes of the BRep
         */
        [[nodiscard]] BRepMeshesInspectionResult inspect_brep_meshes() const;
    };
} // namespace geode