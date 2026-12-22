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
#include <vector>

#include <absl/container/linked_hash_map.h>

#include <geode/basic/logger.hpp>
#include <geode/basic/types.hpp>
#include <geode/basic/uuid.hpp>

#include <geode/inspector/inspection/common.hpp>

namespace geode
{
    /*!
     * Issues found by one inspection of a mesh or a model: a description of
     * what is inspected, and a list of issues. The message of each issue is
     * only available in string()
     */
    template < typename IssueType >
    class InspectionIssues
    {
    public:
        /*!
         * Create a list of issues without issue, describing what is inspected
         */
        explicit InspectionIssues( std::string_view issue_description )
            : description_{ issue_description }
        {
        }

        /*!
         * Create a list of issues without issue, with a default description
         */
        InspectionIssues() = default;

        /*!
         * Set the description of what is inspected
         */
        void set_description( std::string_view issue_description )
        {
            description_ = to_string( issue_description );
        }

        /*!
         * Return the number of issues
         */
        [[nodiscard]] index_t nb_issues() const
        {
            return issues_.size();
        }

        /*!
         * Add an issue at the end of the list, with the message describing it
         * in string()
         */
        void add_issue( IssueType issue, std::string message )
        {
            issues_.emplace_back( std::move( issue ) );
            messages_.emplace_back( std::move( message ) );
        }

        /*!
         * Return the description of what is inspected
         */
        [[nodiscard]] std::string_view description() const
        {
            return description_;
        }

        [[nodiscard]] std::string string() const
        {
            std::string message;
            append_string( message );
            return message;
        }

        void append_string( std::string& message ) const
        {
            if( issues_.empty() )
            {
                absl::StrAppend(
                    &message, "no issues with ", description_, "\n" );
                return;
            }
            auto size = message.size() + description_.size() + 32;
            for( const auto& issue : messages_ )
            {
                size += issue.size() + 2;
            }
            message.reserve( size );
            absl::StrAppend(
                &message, issues_.size(), " issues with ", description_ );
            for( const auto& issue : messages_ )
            {
                absl::StrAppend( &message, "\n\t", issue );
            }
            message.append( "\n" );
        }

        /*!
         * Return the list of the issues, in the order they were found
         */
        [[nodiscard]] const std::vector< IssueType >& issues() const
        {
            return issues_;
        }

    private:
        std::string description_{
            "Default inspection issue message. This message "
            "should have been overriden."
        };
        std::vector< IssueType > issues_;
        std::vector< std::string > messages_;
    };

    /*!
     * Issues found by one inspection of the components of a model: a
     * description of what is inspected, and the issues (InspectionIssues) of
     * each component having some, indexed by the uuid of the component
     */
    template < typename IssueType >
    class InspectionIssuesMap
    {
    public:
        /*!
         * Create a map without issue, describing what is inspected
         */
        explicit InspectionIssuesMap( std::string_view issue_description )
            : description_{ issue_description }
        {
        }

        /*!
         * Create a map without issue, with a default description
         */
        InspectionIssuesMap() = default;

        /*!
         * Set the description of what is inspected
         */
        void set_description( std::string_view issue_description )
        {
            description_ = to_string( issue_description );
        }

        /*!
         * Return the description of what is inspected
         */
        [[nodiscard]] std::string_view description() const
        {
            return description_;
        }

        /*!
         * Return the total number of issues, summed over every component of the
         * map
         */
        [[nodiscard]] index_t nb_issues() const
        {
            index_t nb{ 0 };
            for( const auto& issues : issues_map_ )
            {
                nb += issues.second.nb_issues();
            }
            return nb;
        }

        /*!
         * Return the number of components having at least one issue
         */
        [[nodiscard]] index_t nb_components_with_issues() const
        {
            return issues_map_.size();
        }

        /*!
         * Add the issues of the component with this uuid; nothing is added when
         * there is no issue, and nothing is replaced when the component already
         * has issues in the map
         */
        void add_issues_to_map(
            const uuid& id_to_issues, InspectionIssues< IssueType > issues )
        {
            if( issues.nb_issues() == 0 )
            {
                return;
            }
            issues_map_.emplace( id_to_issues, std::move( issues ) );
        }

        [[nodiscard]] std::string string() const
        {
            if( issues_map_.empty() )
            {
                return absl::StrCat( "no issues with ", description_, "\n" );
            }
            auto message =
                absl::StrCat( nb_issues(), " issues with ", description_ );
            for( const auto& issues : issues_map_ )
            {
                message.append( "\n\t" );
                issues.second.append_string( message );
            }
            absl::StrAppend( &message, "\n" );
            return message;
        }

        /*!
         * Return the issues (InspectionIssues) of each component with issues,
         * indexed by its uuid, in the order the components were added
         */
        [[nodiscard]] const absl::linked_hash_map< uuid,
            InspectionIssues< IssueType > >&
            issues_map() const
        {
            return issues_map_;
        }

    private:
        std::string description_{
            "Default inspection issue message. This message "
            "should have been overriden."
        };
        absl::linked_hash_map< uuid, InspectionIssues< IssueType > >
            issues_map_;
    };
} // namespace geode