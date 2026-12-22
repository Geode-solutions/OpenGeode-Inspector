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

namespace geode
{
    FORWARD_DECLARATION_DIMENSION_CLASS( SolidMesh );
} // namespace geode

namespace geode
{
    /*!
     * Inspection of the isolated vertices of a SolidMesh: the vertices that are
     * in no polyhedron
     */
    template < index_t dimension >
    class opengeode_inspector_inspection_api SolidMeshIsolation
    {
        OPENGEODE_DISABLE_COPY( SolidMeshIsolation );
        OPENGEODE_TEMPLATE_ASSERT_3D( dimension );

    public:
        /*!
         * Create the inspector of the isolated vertices of this mesh
         */
        explicit SolidMeshIsolation( const SolidMesh< dimension >& mesh );

        ~SolidMeshIsolation();

        /*!
         * Return true if a vertex is in no polyhedron
         */
        [[nodiscard]] bool mesh_has_isolated_vertices() const;

        /*!
         * Return the InspectionIssues listing the indices of the vertices that
         * are in no polyhedron
         */
        [[nodiscard]] InspectionIssues< index_t > isolated_vertices() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
    ALIAS_3D( SolidMeshIsolation );
} // namespace geode
