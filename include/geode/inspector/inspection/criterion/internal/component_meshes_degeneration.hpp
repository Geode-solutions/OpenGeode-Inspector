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

#include <absl/container/flat_hash_set.h>

#include <geode/inspector/inspection/common.hpp>
#include <geode/inspector/inspection/information.hpp>

namespace geode
{
    FORWARD_DECLARATION_DIMENSION_CLASS( Line );
    FORWARD_DECLARATION_DIMENSION_CLASS( Surface );
    ALIAS_2D_AND_3D( Line );
    ALIAS_2D_AND_3D( Surface );
    struct uuid;
    struct PolygonEdge;
} // namespace geode

namespace geode
{
    namespace internal
    {
        /*!
         * Adds the small edges of the active Lines of a Model (BRep, Section
         * or Wire) to the issues map, indexed by Line.
         */
        template < typename Model >
        void add_lines_small_edges( const Model& model,
            InspectionIssuesMap< index_t >& components_small_edges,
            double threshold );

        /*!
         * Class for inspecting the degeneration of elements in the Component
         * Meshes of a Model (BRep or Section).
         */
        template < typename Model >
        class ComponentMeshesDegeneration
        {
            OPENGEODE_DISABLE_COPY( ComponentMeshesDegeneration );

        public:
            virtual ~ComponentMeshesDegeneration();

            void add_small_edges( InspectionIssuesMap< index_t >& issues_map,
                double threshold ) const;

            void add_small_height_polygons(
                InspectionIssuesMap< index_t >& issues_map,
                double threshold ) const;

            void add_degenerated_edges(
                InspectionIssuesMap< index_t >& issues_map ) const;

            void add_degenerated_polygons(
                InspectionIssuesMap< index_t >& issues_map ) const;

        protected:
            explicit ComponentMeshesDegeneration( const Model& model );

            [[nodiscard]] const Model& model() const;

        private:
            const Model& model_;
            mutable absl::flat_hash_set< uuid > enabled_edges_surfaces_;
        };
    } // namespace internal
} // namespace geode