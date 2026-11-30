/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_locale_string_write.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 25.5.2 (R469).
********************************************************************************
*/

/*
 * R469 non-compliant — MISRA C++:2023 Rule 25.5.2, the write half. The rule extends to the
 * character pointers inside the structure localeconv returns, as MISRA C Rule 21.19 does, so
 * a write through one of them is a breach whatever the pointer to the structure says -- and
 * so is a write through the string getenv returns. The detector is the one the C rule uses.
 *
 * Only two of the rule's four functions appear: Rule 25.5.1 forbids setlocale outright and
 * Rule 21.2.2 forbids strerror.
 */
#include <clocale>
#include <cstdlib>
#include <cstring>

namespace corpus
{
void write_through_a_member()
{
    const std::lconv* numbers = std::localeconv();

    numbers->grouping[0] = '\3';                        //@ R469
}

void write_through_the_point()
{
    const std::lconv* numbers = std::localeconv();

    *numbers->decimal_point = ',';                      //@ R469
    numbers->thousands_sep[0]++;                        //@ R469
}

void write_through_the_call()
{
    std::localeconv()->negative_sign[0] = '-';          //@ R469
}

void write_into_the_environment()
{
    std::getenv("HOME")[0] = '/';                       //@ R469
}
} // namespace corpus
