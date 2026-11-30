/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_bitfields_errno.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 12.2.2 and 22.4.1 (R405, R464).
********************************************************************************
*/

/*
 * R405 / R464 non-compliant — MISRA C++:2023 Rules 12.2.2 and 22.4.1. Bit-fields
 * whose type states neither a width nor a signedness — a character type, whose
 * signedness is implementation-defined, and an enumeration with no fixed
 * underlying type, whose width is too; and errno assigned something other than
 * the literal zero, which overwrites what the library reports through it.
 *
 * Every bit-field here also draws Rule 12.2.1, which advises against declaring
 * one at all.
 */
#include <cerrno>
#include <cstdint>

namespace corpus
{
enum Loose                                  //@ R394 R395
{
    low  = 1,
    high = 300
};

enum class Fixed : std::uint8_t
{
    first = 1,
    last  = 200
};

struct Registers
{
    char          text_field : 4;           //@ R404 R405
    wchar_t       wide_field : 4;           //@ R404 R405
    Loose         loose_field : 4;          //@ R404 R405
    Fixed         narrow_field : 2;         //@ R404 R405
    std::uint32_t proper_field : 4;         //@ R404
};

void reports_through_errno()
{
    errno = 5;                              //@ R464
}

void adds_to_errno()
{
    errno += 1;                             //@ R464
}
} // namespace corpus
