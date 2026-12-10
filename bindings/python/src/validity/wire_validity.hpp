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

#include <string>

#include <geode/model/representation/core/wire.hpp>

#include <geode/inspector/validity/object_validity.hpp>
#include <geode/inspector/validity/wire_validity.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    inline void define_wire_validity( pybind11::module& module )
    {
        module.def( "is_wire_valid", &is_wire_valid, pybind11::arg( "wire" ),
            ReleaseGil(),
            "Inspect the Wire (meshes and topology, as WireInspector does) "
            "and return an ObjectValidity with the report of every "
            "inspection that found issues. A Wire is a single connected "
            "open chain of Lines: branching, disconnected chains and closed "
            "chains are reported" );
    }
} // namespace geode
