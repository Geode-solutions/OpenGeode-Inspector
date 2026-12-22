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
#include <geode/model/representation/core/brep.hpp>

#include <geode/inspector/inspection/criterion/manifold/brep_meshes_manifold.hpp>

#include "../../../docstrings.hpp"
#include "../../information.hpp"
#include <geode/bindings/python/doc.hpp>
#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_brep_meshes_manifold( pybind11::module& module )
    {
        auto edge = pybind11::class_< BRepNonManifoldEdge >(
            module, "BRepNonManifoldEdge", DOC( BRepNonManifoldEdge ) );
        edge.def( pybind11::init<>(),
                "Create an edge between the unique vertices 0 and 0, without "
                "component" )
            .def(
                pybind11::init( []( const std::array< index_t, 2 >& vertices,
                                    const std::vector< uuid >& component_ids ) {
                    return BRepNonManifoldEdge{ vertices, component_ids };
                } ),
                pybind11::arg( "edge" ), pybind11::arg( "component_ids" ),
                "Create the non manifold edge between the two unique vertices "
                "of edge, belonging to the components with these uuids" );
        def_readwrite_named( edge, "edge", &BRepNonManifoldEdge::edge,
            DOC( BRepNonManifoldEdge, edge ) );
        def_readwrite_named( edge, "component_ids",
            &BRepNonManifoldEdge::component_ids,
            DOC( BRepNonManifoldEdge, component_ids ) );

        auto facet = pybind11::class_< BRepNonManifoldFacet >(
            module, "BRepNonManifoldFacet", DOC( BRepNonManifoldFacet ) );
        facet
            .def( pybind11::init<>(),
                "Create a facet without unique vertex or component" )
            .def(
                pybind11::init( []( const PolygonVertices& vertices,
                                    const std::vector< uuid >& component_ids ) {
                    return BRepNonManifoldFacet{ vertices, component_ids };
                } ),
                pybind11::arg( "facet" ), pybind11::arg( "component_ids" ),
                "Create the non manifold facet made of these unique "
                "vertices, belonging to the components with these uuids" );
        def_readwrite_named( facet, "facet", &BRepNonManifoldFacet::facet,
            DOC( BRepNonManifoldFacet, facet ) );
        def_readwrite_named( facet, "component_ids",
            &BRepNonManifoldFacet::component_ids,
            DOC( BRepNonManifoldFacet, component_ids ) );

        do_define_information< BRepNonManifoldEdge >(
            module, "BRepNonManifoldEdge", "a BRepNonManifoldEdge" );
        do_define_information< BRepNonManifoldFacet >(
            module, "BRepNonManifoldFacet", "a BRepNonManifoldFacet" );

        auto result =
            define_inspection_result< BRepMeshesManifoldInspectionResult >(
                module, "BRepMeshesManifoldInspectionResult",
                DOC( BRepMeshesManifoldInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesManifoldInspectionResult,
            meshes_non_manifold_vertices,
            DOC( BRepMeshesManifoldInspectionResult,
                meshes_non_manifold_vertices ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesManifoldInspectionResult,
            meshes_non_manifold_edges,
            DOC( BRepMeshesManifoldInspectionResult,
                meshes_non_manifold_edges ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesManifoldInspectionResult,
            meshes_non_manifold_facets,
            DOC( BRepMeshesManifoldInspectionResult,
                meshes_non_manifold_facets ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesManifoldInspectionResult,
            brep_non_manifold_edges,
            DOC(
                BRepMeshesManifoldInspectionResult, brep_non_manifold_edges ) );
        INSPECTION_RESULT_MEMBER( result, BRepMeshesManifoldInspectionResult,
            brep_non_manifold_facets,
            DOC( BRepMeshesManifoldInspectionResult,
                brep_non_manifold_facets ) );

        pybind11::class_< BRepComponentMeshesManifold >( module,
            "BRepComponentMeshesManifold", DOC( BRepComponentMeshesManifold ) )
            .def( pybind11::init< const BRep& >(), pybind11::arg( "brep" ),
                pybind11::keep_alive< 1, 2 >(),
                DOC( BRepComponentMeshesManifold,
                    BRepComponentMeshesManifold ) ". The inspector keeps the "
                                                  "BRep alive" )
            .def( "inspect_brep_manifold",
                &BRepComponentMeshesManifold::inspect_brep_manifold,
                ReleaseGil(),
                DOC( BRepComponentMeshesManifold, inspect_brep_manifold ) );
    }
} // namespace geode
