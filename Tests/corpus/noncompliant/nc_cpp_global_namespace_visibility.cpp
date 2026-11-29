/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_global_namespace_visibility.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.0.3 (R328).
********************************************************************************
*/

/*
 * R328 non-compliant — MISRA C++:2023 Rule 6.0.3: the two clauses of its
 * amplification, and the one form of its main sentence that introduces a name
 * without declaring an entity.
 *
 * The amplification adds two constructs that declare no name in the global
 * namespace and are prohibited anyway, because each makes another namespace's
 * names appear as though they were: a using-directive and an inline namespace.
 * Neither was detected until 2026-09-05 — the inline-namespace branch existed
 * but no caller could reach it, and the using-directive clause had no code at
 * all.
 *
 * The **using-declaration** below belongs to the rule's main sentence instead,
 * and was the third and last thing this rule could not see (2026-09-06). It is
 * here rather than in nc_cpp_scope_and_form.cpp because the neighbours that
 * prove it right — the same declaration one scope down, in a block, and inside
 * a class — are the kind this pair already carries.
 *
 * Every *entity* this file declares is inside a namespace, so the rest of the
 * main sentence stays silent and each marker below is one of these three
 * clauses.
 * The compliant neighbours are deliberately here rather than only in the
 * compliant fixture: the reopening of an inline namespace, an anonymous one, an
 * inline namespace one scope down and a block-scope using-directive are the
 * shapes a first cut of this reports, and an unmarked line in this file is as
 * much a test as a marked one.
 *
 * The unnamed *inline* namespace, which is exempt too, is in the compliant
 * fixture instead and not here: one scope holds one unnamed namespace, so a
 * file writing both forms is ill-formed — "non-inline namespace cannot be
 * reopened as inline" — and a fixture that does not parse passes vacuously.
 */
#include <cstdint>

namespace corpus
{
void handle(std::int32_t value);

namespace inner
{
void nested(std::int32_t value);
}

inline namespace version_1  // compliant: an inline namespace, but not the global one
{
void versioned(std::int32_t value);
}

using namespace inner;      // compliant: a using-directive, but not in the global namespace
}

namespace                   // compliant: note 2 — the names have no external linkage
{
void internal_only(std::int32_t value);
}

inline namespace exposed    //@ R328
{
void from_exposed(std::int32_t value);
}

namespace exposed           // compliant: a reopening writes no inline keyword of its own
{
void also_from_exposed(std::int32_t value);
}

using namespace corpus;         //@ R328

using namespace corpus::inner;  //@ R328

using namespace ::exposed;      //@ R328

namespace shorthand = corpus::inner;    // compliant: a namespace alias is exempt

namespace corpus
{
void uses_names_in_a_block()
{
    using namespace ::exposed;  // compliant: block scope, not the global namespace

    also_from_exposed(1);
    from_exposed(2);
}
}

/*
 * The main sentence's using-declaration form. Each of these introduces a name
 * into the global namespace, which is what the rule forbids, and the standard's
 * own example marks exactly this shape non-compliant.
 */
namespace hidden
{
namespace
{
void with_internal_linkage(std::int32_t value);
}
}

extern "C" void with_c_linkage_here();

using corpus::handle;                       //@ R328
using corpus::inner::nested;                //@ R328
using ::exposed::from_exposed;              //@ R328

/*
 * A C++17 declarator list introduces two names and is two violations. It is the
 * reason this clause reports at the introduced name rather than at the `using`
 * keyword: both declarations share one begin location, and report_once keys on
 * the rule and the location alone, so reporting there would silently drop the
 * second. Two markers, and the pair is what proves it.
 */
using corpus::versioned, ::exposed::also_from_exposed;      //@ R328 R328

/*
 * Neither exemption the rule grants elsewhere transfers to this form, and both
 * are pinned here rather than left to be rediscovered. Note 2 permits names
 * declared *inside* an anonymous namespace; dragging one out into the global
 * namespace is not that. And a using-declaration cannot carry a language-linkage
 * specifier at all, so naming an extern "C" function does not make it an
 * extern "C" declaration.
 */
using hidden::with_internal_linkage;        //@ R328
using ::with_c_linkage_here;                //@ R328
