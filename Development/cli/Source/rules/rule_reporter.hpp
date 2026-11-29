/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: rule_reporter.hpp
* Description: Internal helper that turns a detected rule breach into a stored
*              Violation, shared by the AST and preprocessor detectors.
********************************************************************************
*/

#pragma once

#include <llvm/Support/Path.h>

#include <cstdint>

#include <set>
#include <string>
#include <utility>

#include <clang/Basic/SourceLocation.h>
#include <clang/Basic/FileEntry.h>
#include <clang/Basic/SourceManager.h>

#include <catalog/catalog.hpp>
#include <violation/violation.hpp>

namespace mind_the_ast
{
    namespace detail
    {
        /*
         *   Turns a (rule, location, message) into a stored Violation, filling the
         *   catalog-defined fields and dropping locations in code the project does not
         *   own.
         *
         *   **Reporting scope is every file that is not a system header.** It used to be
         *   the translation unit's own main file, and that was the single largest
         *   coverage gap in the product rather than a safety measure: a memory-mapped
         *   register is a union of bit-fields declared in a header, always, so MISRA C
         *   chapters 6 and 19 were structurally silent on the construct embedded
         *   firmware is built from — 2 178 findings on one build that the tool already
         *   computed and discarded. In C++ it was worse: a class *definition* lives in a
         *   header by construction, so Rule 15.0.1 and every other rule about a class
         *   reported nothing at all, anywhere.
         *
         *   A system header is still dropped — a library's declarations are not the
         *   project's to fix — and `--no-report <glob>` remains the lever for code the
         *   project ships but did not write.
         *
         *   It is also the **language gate**, and that is a correctness guarantee rather
         *   than a tidiness one. mind-the-ast now analyses C and C++ in one run, but a rule
         *   states a guideline of exactly one standard: MISRA C's Rule 8.4 says an external
         *   definition must be preceded by a declaration, which in C++ a member function
         *   satisfies merely by being in its class — measured, that one rule produced seven
         *   wrong findings on 35 lines of C++. So every finding is dropped unless the
         *   rule's standard matches the language of the unit it was found in, and detectors
         *   need not each remember to ask.
         *
         *   Where the two standards state the same requirement, one detector serves both
         *   and picks the ID with RuleVisitor::twin — this gate then keeps whichever
         *   belongs to the unit in hand.
         *
         *   And it is the **disapplied gate**. A guideline the standard itself ships as
         *   Disapplied is one MISRA has withdrawn: Compliance 2020 §5.1 says violations
         *   of a disapplied guideline "are disregarded altogether", so reporting one is
         *   not a strict reading of the standard but a departure from it. MISRA C:2025
         *   disapplies Rule 15.5 (a single point of exit), which was 1 591 of 68 747
         *   findings on the reference set — 2.3 % of everything the tool said, about a
         *   rule the standard had already withdrawn.
         *
         *   The detector stays: a project is free to re-apply a disapplied guideline in
         *   its re-categorization plan, and when that plan exists this gate is where it
         *   will read from.
         *
         *   **Only the standard's withdrawal is dropped here**. A guideline the PLAN
         *   disapplies is still reported through this class, with the category
         *   "Disapplied": the evidence report's first line is what was found under
         *   the categories the standard publishes, so those findings have to be
         *   counted in the same run. analyzer.cpp counts them per guideline and
         *   removes them before anything reports or judges the run, which is why no
         *   reader downstream of the analyser ever sees one.
         *
         *   It is also where a finding is **deduplicated by physical location**, which
         *   C++ made necessary: template instantiations are traversed (see
         *   RuleVisitor::shouldVisitTemplateInstantiations), so one written line is
         *   reached once for the pattern and once more for every instantiation. A
         *   template used with four types would otherwise report its defect five
         *   times at the same line.
         *
         *   The key is the rule, the physical location and the message. Location
         *   alone is too coarse: one rule can legitimately report twice at one place
         *   for different reasons — Rule 6.4.2 reports at a derived member once per
         *   base function it conceals — and those messages differ, so they survive.
         *   Two findings identical in all three are indistinguishable to a reader,
         *   and collapsing them is what a reader would want.
         *
         *   This is per translation unit. The other half — one finding for a header
         *   included by thirteen units rather than thirteen — is done once over the
         *   merged set in analyzer.cpp, on the same key plus Violation::file_key, which
         *   is the canonical path this class fills in.
         */
        class RuleReporter
        {
        public:
            RuleReporter(clang::SourceManager& source_manager, Violations& out,
                         const Catalog& catalog, RuleLanguage language)
                : source_manager(source_manager), out(out), catalog(catalog), language(language)
            {
            }

        public:
            void report(const std::string& rule_id, clang::SourceLocation location,
                        std::string message)
            {
                // The finding must be in code the project owns: anywhere at all except
                // a system header, whose declarations belong to whoever wrote the
                // library.
                //
                // Clang's synthesised buffers — the predefined macros and the
                // command-line definitions the preprocessor layer does see directives
                // in — are not system headers and are not real files either, so they
                // are turned away by the file-entry test below rather than by this one.
                const clang::SourceLocation expansion =
                    source_manager.getExpansionLoc(location);
                if (expansion.isInvalid() || source_manager.isInSystemHeader(expansion))
                {
                    return;
                }

                const clang::OptionalFileEntryRef entry =
                    source_manager.getFileEntryRefForID(source_manager.getFileID(expansion));
                if (!entry.has_value())
                {
                    return; // a virtual buffer, not a file anyone can edit
                }
                const clang::PresumedLoc presumed = source_manager.getPresumedLoc(expansion);
                if (presumed.isInvalid())
                {
                    return;
                }

                const RuleInfo* rule = catalog.find(rule_id);

                // The language gate. An uncatalogued ID cannot be placed in a standard,
                // so it is let through and the test runner's metadata check catches it:
                // silently dropping it would turn a missing catalog entry into a missing
                // detector, which is much harder to see.
                if ((rule != nullptr) && (language_of(*rule) != language))
                {
                    return;
                }

                // The disapplied gate — see the note on the class. A guideline the
                // standard has withdrawn, and the plan has not re-applied, is
                // disregarded altogether. One the plan disapplies passes, carrying
                // the category "Disapplied", to be counted and withheld later.
                if ((rule != nullptr) && withdrawn_by_standard(*rule))
                {
                    return;
                }

                // Deduplicate by rule, physical location and message — see the note
                // on the class. Composed into one key rather than a tuple so the set
                // holds one allocation per finding.
                std::string key = rule_id;
                key += '\0';
                key += presumed.getFilename();
                key += '\0';
                key += std::to_string(presumed.getLine());
                key += '\0';
                key += std::to_string(presumed.getColumn());
                key += '\0';
                key += message;

                if (!seen.insert(std::move(key)).second)
                {
                    return;
                }

                Violation violation;
                violation.rule_id      = rule_id;
                violation.standard_ref = (rule != nullptr) ? rule->standard_ref : std::string();
                violation.category     = (rule != nullptr) ? rule->category : std::string();
                violation.severity     = Catalog::severity_for(violation.category);
                // The identity behind the spelling, for the cross-unit deduplication
                // that reporting from headers makes necessary -- and, since 2026-09-16,
                // the answer to a path the build spelled relatively.
                const llvm::StringRef real    = entry->getFileEntry().tryGetRealPathName();
                const llvm::StringRef spelled = presumed.getFilename();

                // A compilation database may say 'clang -c sensor.c', and then this is
                // what every consumer of the report is given: a path relative to a
                // directory the report does not name. The damage is not only that a
                // viewer cannot open it. apply_deviations makes a record's anchor
                // ABSOLUTE and then compares it against this, so on such a project an
                // anchored deviation could never match -- it was accepted, validated,
                // and reported as covering nothing, whatever the viewer wrote into it.
                // Resolved once, here, where the violation is recorded, rather than
                // guessed at by each reader.
                //
                // Only a RELATIVE spelling is replaced, so a path the build already
                // stated absolutely is passed through untouched and no existing report
                // moves. And only when the two name the same file: a #line directive can
                // make the presumed name something other than the file on disk, and the
                // report must then say what the directive says.
                const bool same_file =
                    llvm::sys::path::filename(real) == llvm::sys::path::filename(spelled);

                violation.file =
                    (!real.empty() && same_file && llvm::sys::path::is_relative(spelled))
                        ? real.str()
                        : spelled.str();

                violation.line    = static_cast<uint32_t>(presumed.getLine());
                violation.column  = static_cast<uint32_t>(presumed.getColumn());
                violation.message = std::move(message);

                violation.file_key = real.empty() ? entry->getName().str() : real.str();

                out.push_back(std::move(violation));
            }

        private:
            clang::SourceManager& source_manager;
            Violations&           out;
            const Catalog&        catalog;
            RuleLanguage          language;

            // Every finding already reported by this unit, as the key described on the
            // class. One reporter serves one translation unit, which is the scope the
            // instantiation duplicates arise in.
            std::set<std::string> seen;
        };
    } // namespace detail
} // namespace mind_the_ast
