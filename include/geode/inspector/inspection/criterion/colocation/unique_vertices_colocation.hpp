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
    class Wire;
    class Section;
    class BRep;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the colocation of the unique vertices of a
     * model
     */
    struct opengeode_inspector_inspection_api UniqueVerticesInspectionResult
    {
        /*!
         * InspectionIssues: the groups of colocated unique vertices (lists of
         * unique vertex indices)
         */
        InspectionIssues< std::vector< index_t > >
            colocated_unique_vertices_groups{ "colocated unique vertices" };
        /*!
         * InspectionIssues: the unique vertices linked to mesh vertices at
         * different positions
         */
        InspectionIssues< index_t > unique_vertices_linked_to_different_points{
            "unique vertex refering multiple positions"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the colocation of the unique vertices of a model (BRep,
     * Section or Wire). The positions of the unique vertices are computed at
     * the first inspection and kept: create a new inspector after modifying
     * the model
     */
    template < typename Model >
    class UniqueVerticesColocation
    {
        OPENGEODE_DISABLE_COPY( UniqueVerticesColocation );

    public:
        /*!
         * Create the inspector of the unique vertices of this model
         */
        explicit UniqueVerticesColocation( const Model& model );

        ~UniqueVerticesColocation();

        /*!
         * Return true if a unique vertex is linked to mesh vertices that are
         * not colocated
         */
        [[nodiscard]] bool
            model_has_unique_vertices_linked_to_different_points() const;

        /*!
         * Return true if two unique vertices are colocated (unique vertices
         * linked to no mesh vertex are ignored)
         */
        [[nodiscard]] bool model_has_colocated_unique_vertices() const;

        /*!
         * Return the UniqueVerticesInspectionResult: the groups of colocated
         * unique vertices and the unique vertices linked to mesh vertices at
         * different positions
         */
        [[nodiscard]] UniqueVerticesInspectionResult
            inspect_unique_vertices() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };

    using WireUniqueVerticesColocation = UniqueVerticesColocation< Wire >;
    using SectionUniqueVerticesColocation = UniqueVerticesColocation< Section >;
    using BRepUniqueVerticesColocation = UniqueVerticesColocation< BRep >;
} // namespace geode