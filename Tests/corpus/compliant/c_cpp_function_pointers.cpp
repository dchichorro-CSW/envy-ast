/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_function_pointers.cpp
* Description: Compliant C++ case: function pointers.
********************************************************************************
*/

/*
 * A permanent must-not-flag case for a false positive found while adding R469
 * (25.5.2), and the reason it is worth a fixture of its own.
 *
 * Clang manufactures a ParmVarDecl for each parameter of a function *type*
 * written inside a declarator — the 'std::int32_t' in 'void (*p)(std::int32_t)'.
 * There is no function for it to belong to, so its DeclContext is the
 * translation unit, and every test of the form "is this declared at namespace
 * scope" answered yes for it. R328 (6.0.3) and R340 (6.7.2) both asked exactly
 * that, so every function pointer in a unit produced two findings, wherever it
 * was written: an alias, a parameter, a local, a data member.
 *
 * Nothing in this file breaches any rule.
 */
#include <cstdint>

namespace corpus
{
using Handler = void (*)(std::int32_t);

void takes_a_callback(void (*callback)(std::int32_t));

void local_function_pointer()
{
    void (*handler)(std::int32_t) = nullptr;

    takes_a_callback(handler);
}

struct Holder
{
    void (*member)(std::int32_t);
};

Handler chooses_a_handler(Handler fallback)
{
    return fallback;
}
} // namespace corpus
