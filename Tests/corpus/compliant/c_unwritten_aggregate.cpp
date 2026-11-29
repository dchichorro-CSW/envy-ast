/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_unwritten_aggregate.cpp
* Description: Compliant case for MISRA C++:2023 Rule 11.6.2 (R402).
********************************************************************************
*/

/*
 * R402 - MISRA C++:2023 Rule 11.6.2: the shapes C does not have, and two that
 * cost a false positive before a line of this was written.
 *
 * `VarDecl::hasInit()` IS USELESS IN C++, which is the trap the whole C++ half
 * turns on: every class-type local carries a CXXConstructExpr, so a genuinely
 * indeterminate `Plain v;` and a fully constructed `Ctor c;` answer it the same.
 * The question has to be what that construction DOES.
 *
 * Two reviewers found the two shapes below independently and each is a finding
 * on correct code against a MANDATORY guideline, which is the worst outcome
 * available here: MISRA permits no deviation, so it fails a build with no remedy
 * but changing code that is right.
 *
 *   value_initialised()  -- `T v = T();` and `T v{}` ZERO the object. It is the
 *                           generic idiom for zeroing a template parameter, so
 *                           reporting it would report the correct form of the
 *                           very thing this rule asks for. Clang marks it on the
 *                           node, and nothing in the argument count shows it.
 *
 *   static_member()      -- MemberExpr is ONE node standing for five constructs
 *                           and only one of them reads the base. Naming a static
 *                           data member through an object evaluates the object as
 *                           a discarded-value expression and reads nothing of it.
 *
 * Everything here is correct C++ and must produce nothing under R402.
 */
#include <cstdint>

namespace corpus
{
    struct Plain
    {
        std::int32_t first;
        std::int32_t second;
    };

    struct Policy
    {
        static std::int32_t attempts; //@ R340
        std::int32_t        scratch;
    };

    struct Defaulted
    {
        std::int32_t first  = 0;
        std::int32_t second = 0;
    };

    struct Constructed
    {
        Constructed() : held(0)
        {
        }

        std::int32_t held;
    };

    std::int32_t value_initialised()
    {
        const Plain held = Plain();

        return held.first;
    }

    std::int32_t brace_initialised()
    {
        const Plain held{};

        return held.second;
    }

    std::int32_t static_member()
    {
        Policy held; //@ R420

        return held.attempts;
    }

    std::int32_t default_member_initialiser()
    {
        const Defaulted held;

        return held.first;
    }

    std::int32_t constructor_runs()
    {
        const Constructed held;

        return held.held;
    }

    /* A reference binds without a cast node of any kind, so the occurrence is a
       bare mention -- which the inversion disqualifies by default rather than by
       a rule written for it. */
    std::int32_t bound_to_a_reference()
    {
        Plain  held; //@ R420
        Plain& seen = held;

        seen.first = 1;

        return held.first;
    }

    /* An implicit capture writes the object with NOTHING in the capture list to
       see, so a traversal that stopped at the closure would miss the write and
       report this. It is why lambda bodies are walked. */
    std::int32_t written_inside_a_lambda()
    {
        Plain held; //@ R420
        auto  set = [&held]() { held.first = 1; };

        set();

        return held.first;
    }
} // namespace corpus
