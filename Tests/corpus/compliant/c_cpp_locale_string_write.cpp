/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_locale_string_write.cpp
* Description: Compliant case for MISRA C++:2023 Rule 25.5.2 (R469).
********************************************************************************
*/

/*
 * R469 compliant — MISRA C++:2023 Rule 25.5.2, the write half. The structure written through
 * is the program's own, or a pointer is sometimes pointed at the program's own; the library's
 * strings are only read. Where the structure came from is asked, not assumed from its type.
 * The program's own grouping string is a global array, which Rules 6.7.2 and 11.3.1 have
 * their say about.
 */
#include <clocale>
#include <cstdint>

namespace corpus
{
char g_grouping[4] = "\3";                           //@ R340 R399

void write_through_the_programs_own()
{
    std::lconv mine {};

    mine.grouping    = &g_grouping[0];
    mine.grouping[1] = '\0';
}

void pointer_sometimes_the_programs_own(std::int32_t use_library)
{
    std::lconv        mine {};
    const std::lconv* numbers = &mine;

    mine.grouping = &g_grouping[0];

    if (use_library != 0)
    {
        numbers = std::localeconv();
    }

    numbers->grouping[0] = '\2';
}

char read_the_point()
{
    const std::lconv* numbers = std::localeconv();

    return numbers->decimal_point[0];
}
} // namespace corpus
