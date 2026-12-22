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

#include <geode/model/mixin/core/component_mesh_element.hpp>

namespace geode
{
    class Section;
    class BRep;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the intersections between the meshes of the
     * components of a model
     */
    struct
        opengeode_inspector_inspection_api ElementsIntersectionsInspectionResult
    {
        /*!
         * InspectionIssues: the pairs of intersecting elements, each one given
         * by its component and its element index
         */
        InspectionIssues<
            std::pair< ComponentMeshElement, ComponentMeshElement > >
            elements_intersections{ "intersections" };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the intersections between the meshes of the Lines and
     * Surfaces of a model (BRep or Section). The AABB trees of the meshes are
     * built when the inspector is created
     */
    template < typename Model >
    class ModelMeshesIntersections
    {
        OPENGEODE_DISABLE_COPY( ModelMeshesIntersections );

    public:
        /*!
         * Create the inspector of the intersections of the meshes of this
         * model
         */
        explicit ModelMeshesIntersections( const Model& model );

        ~ModelMeshesIntersections();

        /*!
         * Return true if two polygons of the Surface meshes intersect, whether
         * they are in two Surfaces or in the same one (a contact at unique
         * vertices they share is not an intersection)
         */
        [[nodiscard]] bool model_has_intersecting_surfaces() const;

        /*!
         * Return the ElementsIntersectionsInspectionResult listing the pairs of
         * intersecting elements: polygons of two Surfaces, edges of a Line with
         * polygons of a Surface, and edges of two Lines
         */
        [[nodiscard]] ElementsIntersectionsInspectionResult
            inspect_intersections() const;

        /*!
         * Return the ElementsIntersectionsInspectionResult listing the pairs of
         * intersecting polygons inside the mesh of each Surface
         */
        [[nodiscard]] ElementsIntersectionsInspectionResult
            inspect_surfaces_self_intersections() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };

    using SectionMeshesIntersections = ModelMeshesIntersections< Section >;
    using BRepMeshesIntersections = ModelMeshesIntersections< BRep >;
} // namespace geode