/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_locale_pointers.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 25.5.2 (R469).
********************************************************************************
*/

/*
 * R469 non-compliant — MISRA C++:2023 Rule 25.5.2. The pointers these functions
 * return address storage the implementation owns, and modifying it is undefined;
 * the rule asks that they be held as though they pointed at const.
 *
 * The rule also forbids taking the addresses of the functions themselves, and
 * says why in as many words: through a pointer the call can happen anywhere, so
 * nothing can then check what the result was assigned to. That half is C++-only
 * — MISRA C Rule 21.19 states the const requirement alone.
 *
 * Only two of the rule's four functions appear here. Under the whole rule set
 * the other two cannot be written at all: Rule 25.5.1 forbids setlocale outright
 * and Rule 21.2.2 forbids strerror, so a case naming either would be testing
 * those rules instead of this one.
 */
#include <clocale>
#include <cstdlib>

namespace corpus
{
void held_without_const()
{
    char* path = std::getenv("PATH");                    //@ R469 R302

    static_cast<void>(path);
}

void structure_held_without_const()
{
    std::lconv* conventions = std::localeconv();         //@ R469 R302

    static_cast<void>(conventions);
}

void qualifier_cast_away()
{
    // Casting to a pointer whose pointee is not const is the same act as never
    // having asked for one, which is why the destination of a cast counts.
    char* path = const_cast<char*>(std::getenv("HOME")); //@ R469 R302

    static_cast<void>(path);
}

void address_of_the_function()
{
    char* (*lookup)(const char*) = &std::getenv;         //@ R469 R302

    static_cast<void>(lookup);
}
} // namespace corpus
