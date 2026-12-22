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
     * Result of the inspection of the negative polyhedra in the meshes of the
     * Blocks of a BRep
     */
    struct
        opengeode_inspector_inspection_api BRepMeshesNegativeElementsInspectionResult
    {
        /*!
         * InspectionIssuesMap: the indices of the polyhedra with a negative
         * volume, by Block
         */
        InspectionIssuesMap< index_t > negative_polyhedra{
            "negative polyhedra"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the negative polyhedra in the meshes of the active Blocks
     * of a BRep
     */
    class opengeode_inspector_inspection_api BRepComponentMeshesNegativeElements
    {
        OPENGEODE_DISABLE_COPY( BRepComponentMeshesNegativeElements );

    public:
        /*!
         * Create the inspector of the negative polyhedra of this BRep
         */
        explicit BRepComponentMeshesNegativeElements( const BRep& brep );

        ~BRepComponentMeshesNegativeElements();

        /*!
         * Return the BRepMeshesNegativeElementsInspectionResult: the polyhedra
         * with a negative volume of each Block, as SolidMeshNegativeElements
         * finds them
         */
        [[nodiscard]] BRepMeshesNegativeElementsInspectionResult
            inspect_negative_elements() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode