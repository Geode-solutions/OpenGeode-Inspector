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

#include <string>
#include <utility>

#include <geode/basic/logger.hpp>
#include <geode/basic/progress_logger.hpp>

#include <geode/inspector/inspection/common.hpp>

namespace geode
{
    namespace internal
    {
        /*!
         * Runs one step of an inspection, possibly in a task on another
         * thread than the one of the inspection logger: the step logger,
         * child of the inspection logger, is the implicit parent of the
         * loggers created by the step. Then the inspection logger moves one
         * step forward.
         */
        template < typename Step >
        void inspection_step( ProgressLogger& inspection,
            const std::string& message,
            Step&& step )
        {
            {
                ProgressLogger logger{ inspection, Logger::LEVEL::debug,
                    message, 1 };
                std::forward< Step >( step )();
                logger.increment();
            }
            inspection.increment();
        }

        /*!
         * Task running inspection_step, for async::parallel_invoke.
         */
        template < typename Step >
        [[nodiscard]] auto inspection_task(
            ProgressLogger& inspection, std::string message, Step step )
        {
            return [&inspection, message = std::move( message ),
                       step = std::move( step )] {
                inspection_step( inspection, message, step );
            };
        }

        /*!
         * Task running a step without loggers of its own, for
         * async::parallel_invoke: the inspection logger moves one step
         * forward once the step is done. Use it for criteria that report no
         * progress themselves (e.g. the criteria of a single mesh), instead
         * of a step logger without children.
         */
        template < typename Step >
        [[nodiscard]] auto counted_inspection_task(
            ProgressLogger& inspection, Step step )
        {
            return [&inspection, step = std::move( step )] {
                step();
                inspection.increment();
            };
        }
    } // namespace internal
} // namespace geode
