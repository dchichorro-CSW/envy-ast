/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: violation.cpp
* Description: Deterministic ordering for mind_the_ast::Violation collections.
********************************************************************************
*/

#include "violation.hpp"

#include <algorithm>
#include <tuple>

namespace mind_the_ast
{
    bool violation_precedes(const Violation& lhs, const Violation& rhs)
    {
        // The message is part of the key, not decoration. Two
        // findings of one rule at one location differ only in what
        // they say — Rule 8.3 names the parameter, Rule 5.9 names
        // the other declaration — and a stable sort would then
        // leave them in whatever order the worker threads
        // happened to produce them. The exported report is a
        // public contract; its order must not depend on
        // scheduling, and the result cache made that visible by
        // changing the order a unit's findings arrive in.
        return std::tie(lhs.file, lhs.line, lhs.column, lhs.rule_id, lhs.message) <
               std::tie(rhs.file, rhs.line, rhs.column, rhs.rule_id, rhs.message);
    }

    void sort_violations(Violations& violations)
    {
        /*
         *   std::sort, not std::stable_sort.
         *
         *   Stability would only matter if two findings could tie, and the key is total
         *   for anything that survives: two findings equal on file, line, column, rule
         *   and message are the same finding seen from two translation units, and the
         *   collapse that follows keeps one of them. Every other field they carry is
         *   derived from the rule id, so which copy survives cannot be observed.
         *
         *   stable_sort allocates a buffer the size of the input for a guarantee nothing
         *   here needs. Measured on musl 45 739 findings: 867 ms to 607 ms for one word.
         *
         *   Ranking the file and rule strings into integers was tried on top of this and
         *   removed again: it bought 88 ms for ninety lines, because permuting a struct
         *   holding seven std::strings costs about what the string comparisons did.
         */
        std::sort(violations.begin(), violations.end(), violation_precedes);
    }
} // namespace mind_the_ast
