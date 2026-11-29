/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_basic_numeric_bitfield.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.9.2 (R346).
********************************************************************************
*/

// R346 (C++ Rule 6.9.2) non-compliant: the C++ rule has no bit-field exception, so a
// bit-field declared with a standard integer type is reported where MISRA C's Dir 4.6
// lets it be. R404 is C++ Rule 12.2.1, which advises against bit-fields at all.
#include <cstdint>

namespace corpus
{
struct Fields
{
    unsigned int   ready  : 1;    //@ R346 R404
    signed int     offset : 4;    //@ R346 R404
    unsigned short code   : 8;    //@ R346 R404
};

std::uint32_t code_of( const Fields& fields );
std::uint32_t code_of( const Fields& fields )
{
    return static_cast< std::uint32_t >( fields.code );
}
} // namespace corpus
