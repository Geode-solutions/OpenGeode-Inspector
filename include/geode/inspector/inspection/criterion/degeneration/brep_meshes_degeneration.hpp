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
    class BRep;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the degenerated elements in the meshes of the
     * Lines, Surfaces and Blocks of a BRep
     */
    struct
        opengeode_inspector_inspection_api BRepMeshesDegenerationInspectionResult
    {
        /*!
         * InspectionIssuesMap: the indices of the degenerated edges, by Line,
         * Surface and Block (edge indices of the mesh)
         */
        InspectionIssuesMap< index_t > degenerated_edges{ "degenerated edges" };
        /*!
         * InspectionIssuesMap: the indices of the degenerated polygons, by
         * Surface
         */
        InspectionIssuesMap< index_t > degenerated_polygons{
            "degenerated polygons"
        };
        /*!
         * InspectionIssuesMap: the indices of the degenerated polyhedra, by
         * Block
         */
        InspectionIssuesMap< index_t > degenerated_polyhedra{
            "degenerated polyhedra"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the degenerated edges, polygons and polyhedra in the meshes
     * of the active Lines, Surfaces and Blocks of a BRep. The edges of the
     * Surface and Block meshes are enabled when an inspection finds small edges
     * in them, and disabled again when the inspector is destroyed (if they were
     * not enabled): do not modify the BRep while an inspector exists, and do
     * not inspect or use the same mesh or model from two threads at once
     */
    class opengeode_inspector_inspection_api BRepComponentMeshesDegeneration
    {
        OPENGEODE_DISABLE_COPY( BRepComponentMeshesDegeneration );

    public:
        /*!
         * Create the inspector of the degenerated elements of the meshes of
         * this BRep
         */
        explicit BRepComponentMeshesDegeneration( const BRep& brep );

        ~BRepComponentMeshesDegeneration();

        /*!
         * Return the BRepMeshesDegenerationInspectionResult: the edges and
         * polygons and polyhedra of the meshes that are degenerated (shorter
         * than GLOBAL_EPSILON (1e-6), or with a minimum height of at most
         * GLOBAL_EPSILON (1e-6))
         */
        [[nodiscard]] BRepMeshesDegenerationInspectionResult
            inspect_elements_degeneration() const;

        /*!
         * Return the BRepMeshesDegenerationInspectionResult with the edges (of
         * the Lines, Surfaces and Blocks) shorter than threshold in
         * degenerated_edges, and nothing else
         */
        [[nodiscard]] BRepMeshesDegenerationInspectionResult
            inspect_edges_degeneration( double threshold ) const;

        /*!
         * Return the BRepMeshesDegenerationInspectionResult with the polygons
         * of the Surfaces whose minimum height is at most threshold in
         * degenerated_polygons, and nothing else
         */
        [[nodiscard]] BRepMeshesDegenerationInspectionResult
            inspect_polygons_degeneration( double threshold ) const;

        /*!
         * Return the BRepMeshesDegenerationInspectionResult with the polyhedra
         * of the Blocks whose minimum height is at most threshold in
         * degenerated_polyhedra, and the edges of the Blocks shorter than
         * threshold in degenerated_edges
         */
        [[nodiscard]] BRepMeshesDegenerationInspectionResult
            inspect_polyhedra_degeneration( double threshold ) const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode