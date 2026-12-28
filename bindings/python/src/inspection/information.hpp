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

#include "../docstrings.hpp"
#include <geode/bindings/python/doc.hpp>

#include <string>

#include <geode/mesh/core/solid_mesh.hpp>
#include <geode/mesh/core/surface_mesh.hpp>
#include <geode/model/mixin/core/component_type.hpp>

#include <geode/inspector/inspection/information.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    template < typename IssueType >
    inline void do_define_information( pybind11::module& module,
        const std::string& typestr,
        const std::string& issue_description )
    {
        using InspectionIssues = geode::InspectionIssues< IssueType >;
        const auto name = absl::StrCat( "InspectionIssues", typestr );
        define_string_representation(
            pybind11::class_< InspectionIssues >( module, name.c_str(),
                absl::StrCat( DOC( InspectionIssues ), ". Each issue is ",
                    issue_description )
                    .c_str() )
                .def( pybind11::init<>(),
                    DOC( InspectionIssues, InspectionIssues__ ) )
                .def( pybind11::init< std::string_view >(),
                    pybind11::arg( "issue_description" ),
                    DOC( InspectionIssues,
                        InspectionIssues__issue_description ) )
                .def( "set_description", &InspectionIssues::set_description,
                    pybind11::arg( "issue_description" ),
                    DOC( InspectionIssues, set_description ) )
                .def( "description", &InspectionIssues::description,
                    DOC( InspectionIssues, description ) )
                .def( "nb_issues", &InspectionIssues::nb_issues,
                    DOC( InspectionIssues, nb_issues ) )
                .def( "add_issue", &InspectionIssues::add_issue,
                    pybind11::arg( "issue" ), pybind11::arg( "message" ),
                    DOC( InspectionIssues, add_issue ) )
                .def( "issues", &InspectionIssues::issues,
                    DOC( InspectionIssues, issues ) ),
            []( const InspectionIssues& issues ) {
                return absl::StrCat( python_type_name( issues ),
                    "(description=",
                    python_repr( std::string{ issues.description() } ),
                    ", nb_issues=", issues.nb_issues(), ")" );
            } );

        using InspectionIssuesMap = geode::InspectionIssuesMap< IssueType >;
        const auto map_name = absl::StrCat( "InspectionIssuesMap", typestr );
        define_string_representation(
            pybind11::class_< InspectionIssuesMap >( module, map_name.c_str(),
                absl::StrCat( DOC( InspectionIssuesMap ), ". Each issue is ",
                    issue_description )
                    .c_str() )
                .def( pybind11::init<>(),
                    DOC( InspectionIssuesMap, InspectionIssuesMap__ ) )
                .def( pybind11::init< std::string_view >(),
                    pybind11::arg( "issue_description" ),
                    DOC( InspectionIssuesMap,
                        InspectionIssuesMap__issue_description ) )
                .def( "set_description", &InspectionIssuesMap::set_description,
                    pybind11::arg( "issue_description" ),
                    DOC( InspectionIssuesMap, set_description ) )
                .def( "description", &InspectionIssuesMap::description,
                    DOC( InspectionIssuesMap, description ) )
                .def( "nb_issues", &InspectionIssuesMap::nb_issues,
                    DOC( InspectionIssuesMap, nb_issues ) )
                .def( "nb_components_with_issues",
                    &InspectionIssuesMap::nb_components_with_issues,
                    DOC( InspectionIssuesMap, nb_components_with_issues ) )
                .def( "add_issues_to_map",
                    &InspectionIssuesMap::add_issues_to_map,
                    pybind11::arg( "id_to_issues" ), pybind11::arg( "issues" ),
                    DOC( InspectionIssuesMap, add_issues_to_map ) )
                .def( "issues_map", &InspectionIssuesMap::issues_map,
                    DOC( InspectionIssuesMap,
                        issues_map ) "\n\nReturned as a dict, which is a copy: "
                                     "modifying it does not modify the map" ),
            []( const InspectionIssuesMap& issues ) {
                return absl::StrCat( python_type_name( issues ),
                    "(description=",
                    python_repr( std::string{ issues.description() } ),
                    ", nb_issues=", issues.nb_issues(),
                    ", nb_components_with_issues=",
                    issues.nb_components_with_issues(), ")" );
            } );
    }

    inline void define_information( pybind11::module& module )
    {
        do_define_information< index_t >( module, "Index",
            "an index (of a vertex, an edge, a polygon, a polyhedron or a "
            "unique vertex, depending on the inspection)" );
        do_define_information< std::vector< index_t > >( module, "VectorIndex",
            "a list of indices (a group of colocated vertices, or a loop of "
            "polygons)" );
        do_define_information< PolyhedronFacet >( module, "PolyhedronFacet",
            "a PolyhedronFacet (a facet of a polyhedron)" );
        do_define_information< std::array< index_t, 2 > >( module,
            "ArrayIndex2",
            "a list of two indices (the two vertices of an edge)" );
        do_define_information< PolyhedronFacetVertices >( module,
            "PolyhedronFacetVertices",
            "a list of vertex indices (the vertices of a polyhedron facet)" );
        do_define_information< PolygonEdge >(
            module, "PolygonEdge", "a PolygonEdge (an edge of a polygon)" );
        do_define_information< std::pair< index_t, index_t > >( module,
            "PairIndex", "a pair of indices (two intersecting elements)" );
        do_define_information< uuid >(
            module, "UUID", "a uuid (the identifier of a component)" );
        do_define_information< ComponentID >( module, "ComponentID",
            "a ComponentID (the type and the uuid of a component)" );
        do_define_information< std::pair< geode::ComponentMeshElement,
            geode::ComponentMeshElement > >( module, "PairComponentMeshElement",
            "a pair of ComponentMeshElement (two intersecting elements, each "
            "one in the mesh of a component)" );
    }
} // namespace geode
