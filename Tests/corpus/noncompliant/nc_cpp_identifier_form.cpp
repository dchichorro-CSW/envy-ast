/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_identifier_form.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 5.10.1 (R318).
********************************************************************************
*/

/*
 * R318 non-compliant — MISRA C++:2023 Rule 5.10.1. A user-defined identifier must
 * have an appropriate form.
 *
 * This is not the C rule under another number. MISRA C Rule 5.10 reserves a
 * leading underscore *at file scope* and the names the library defines; the C++
 * rule is materially stricter, and the difference shows most plainly in the first
 * case here — a double underscore is reserved wherever it appears, not only at
 * the start of a name.
 *
 * Colliding with a name the implementation already uses is undefined behaviour,
 * and it usually arrives as a link-time surprise rather than as a diagnostic.
 */
#include <cstdint>

// The clause that applies to a macro name and to nothing else: only upper-case
// letters, digits and underscore. The reason the rule gives is about reading — a
// macro is substituted before the compiler sees the code, and the convention is
// what lets a reader tell at a glance that it will happen.
#define lowercase_macro 1                   //@ R318
#define Mixed_Case_Macro 2                  //@ R318
#define _LEADING_UNDERSCORE 3               //@ R318
#define HAS__DOUBLE 4                       //@ R318

namespace corpus
{
std::int32_t my__value = 0;                 //@ R318 R340

std::int32_t _leading = 0;                  //@ R318 R340

// Two contextual keywords and a preprocessor operator: each is legal to declare
// and each takes a name the language has already given a meaning.
class tm                                    //@ R318
{
};

using size_t = std::int32_t;                //@ R318

void has__two_underscores()                 //@ R318
{
}
} // namespace corpus

namespace std
{
// Adding to namespace std is undefined behaviour rather than merely unwise: the
// library is entitled to assume nothing else does.
std::int32_t injected = 0;                  //@ R318 R340
} // namespace std

namespace std17
{
// The same for stdN, whatever N is — those names are held for future revisions.
std::int32_t also_reserved = 0;             //@ R318 R340
} // namespace std17

namespace corpus
{
const std::int32_t uses_the_macros =
    lowercase_macro + Mixed_Case_Macro + _LEADING_UNDERSCORE + HAS__DOUBLE;
} // namespace corpus
