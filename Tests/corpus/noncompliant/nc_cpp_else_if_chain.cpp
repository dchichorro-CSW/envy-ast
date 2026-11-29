/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_else_if_chain.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 9.4.1 (R382).
********************************************************************************
*/

/*
 * R382 non-compliant: an if / else-if chain with no terminating else. Reported
 * once, at the head of the chain — MISRA C++:2023 Rule 9.4.1.
 */
#include <cstdint>
namespace corpus
{
std::int32_t band_of(std::int32_t value)
{
    std::int32_t band = 0;

    if (value < 10)                         //@ R382
    {
        band = 1;
    }
    else if (value < 20)
    {
        band = 2;
    }

    if (value < 30)                         //@ R382
    {
        band = 3;
    }
    else if (value < 40)
    {
        band = 4;
    }
    else if (value < 50)
    {
        band = 5;
    }

    if (value > 100)                        //@ R382
    {
        band = 9;
    }
    else if (value > 90)
    {
        band = 8;
    }

    return band;
}

} // namespace corpus