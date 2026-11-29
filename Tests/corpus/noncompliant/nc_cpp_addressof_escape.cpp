/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_addressof_escape.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 6.8.2 and 6.8.3 (R342, R343).
********************************************************************************
*/

/*
 * R342 and R343 non-compliant — MISRA C++:2023 Rules 6.8.2 and 6.8.3 where the address
 * is taken with std::addressof. The call yields the address '&' yields, and no
 * overloaded operator can stand in its way, so what holds for '&local' holds for it:
 *
 *   - R342: returned, the address of a local, of a parameter passed by value and of
 *     an element of a local array -- each destroyed as the function returns;
 *   - R343: stored, through a pointer parameter the function never retargets and into
 *     a static data member, each of which outlives the local.
 *
 * Until 2026-10-17 std::addressof was not read as taking an address, in either rule.
 */
#include <cstdint>
#include <memory>

namespace corpus
{
struct Registry
{
    static std::int32_t* latest;                //@ R340
};

std::int32_t* Registry::latest = nullptr;       //@ R340

std::int32_t* address_of_local()
{
    std::int32_t local = 0;

    return std::addressof(local);               //@ R342
}

std::int32_t* address_of_parameter(std::int32_t value)
{
    return std::addressof(value);               //@ R342
}

std::int32_t* address_of_element()
{
    std::int32_t row[4] = { 1, 2, 3, 4 };       //@ R399

    return std::addressof(row[0]);              //@ R342
}

void stored_through_parameter(std::int32_t** out)
{
    std::int32_t local = 0;

    *out = std::addressof(local);               //@ R343
}

void stored_in_static_member()
{
    std::int32_t local = 0;

    Registry::latest = std::addressof(local);   //@ R343
}
} // namespace corpus
