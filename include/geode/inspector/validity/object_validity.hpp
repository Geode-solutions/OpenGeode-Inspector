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

#include <geode/inspector/validity/common.hpp>

namespace geode
{
    /*!
     * Validity of a mesh or of a model, as returned by the is_*_valid
     * functions: its list of invalidities is empty when the object is valid,
     * and it then converts to true
     */
    struct opengeode_inspector_validity_api ObjectValidity
    {
        explicit operator bool() const
        {
            return invalidities.empty();
        }

        /*!
         * Return the number of invalidities
         */
        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        /*!
         * The list of invalidities: one message per inspection that found
         * issues, describing them
         */
        std::vector< std::string > invalidities{};
    };
} // namespace geode