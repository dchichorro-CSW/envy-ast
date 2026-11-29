/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_comma_in_macros.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 8.19.1 (R378).
********************************************************************************
*/

/*
 * R378 non-compliant -- MISRA C++:2023 Rule 8.19.1. Comma operators the project wrote in a
 * macro, which were passed over with every other comma a macro supplied.
 */
#include <cstdint>

#define CPP_SEQUENCE(a, b) ((a), (b))               //@ R378 R436
#define CPP_IDENTITY(x) x                           //@ R436

namespace corpus
{
std::int32_t sequences(std::int32_t first, std::int32_t second)
{
    std::int32_t r = CPP_SEQUENCE(first, second);

    r = CPP_IDENTITY((first, r));                   //@ R378
    r = (second, r);                                //@ R378

    return r;
}
} // namespace corpus
