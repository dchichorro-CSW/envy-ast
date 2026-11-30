/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_locale_pointers.cpp
* Description: Compliant case for MISRA C++:2023 Rule 25.5.2 (R469).
********************************************************************************
*/

/*
 * R469 compliant — MISRA C++:2023 Rule 25.5.2. Each result is held as a pointer
 * to const, which is what the rule asks: the compiler then rejects any attempt
 * to write through it, so the undefined behaviour cannot be reached by accident.
 *
 * Calling the functions is not what the rule is about — only how their results
 * are held, and whether their addresses are taken instead of calling them.
 */
#include <clocale>
#include <cstdlib>

namespace corpus
{
bool path_is_set()
{
    const char* const path = std::getenv("PATH");

    return path != nullptr;
}

char decimal_point()
{
    const std::lconv* const conventions = std::localeconv();

    return conventions->decimal_point[0];
}

char first_character_of_home()
{
    // Held as a pointer to const and read through, which is every use the rule
    // permits. The copy is the answer where the value must actually change.
    const char* const home = std::getenv("HOME");

    return (home != nullptr) ? home[0] : '\0';
}

bool grouping_is_empty()
{
    const std::lconv* const conventions = std::localeconv();

    return conventions->grouping[0] == '\0';
}
} // namespace corpus
