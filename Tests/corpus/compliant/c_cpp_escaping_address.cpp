/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_escaping_address.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.3 (R343).
********************************************************************************
*/

/*
 * R343 compliant — MISRA C++:2023 Rule 6.8.3. Each assignment here stores an
 * address in an object that dies no later than what it points at.
 *
 * Three of these are the cases a detector has to get right, and each is the
 * standard's own:
 *
 *   - two automatic objects declared in the *same* scope have, for this rule,
 *     the same lifetime, so one may hold the other's address;
 *   - a parameter shares the scope of the function body, so it and a body-level
 *     local die together; and
 *   - copying one pointer into another is outside the rule altogether. The
 *     right-hand side must be an address-of, an addressof call, or the name of
 *     an array — following what a pointer variable happens to hold is the
 *     analysis this rule was carved out to avoid, and Rule 6.8.1 is what covers
 *     it.
 */
#include <cstdint>

namespace corpus
{
void same_scope()
{
    std::int8_t  local = 0;
    std::int8_t* here  = nullptr;

    here = &local; //@ R302 R302
}

void parameter_shares_the_body_scope(const std::int8_t* given)
{
    std::int8_t local = 0;

    given = &local; //@ R302 R302
}

void copied_from_another_pointer()
{
    std::int8_t* outer = nullptr;

    {
        std::int8_t  local = 0;
        std::int8_t* inner = nullptr;

        inner = &local; //@ R302
        outer = inner; //@ R302 R302
    }
}

void address_of_something_that_outlives_it(const std::int8_t* given)
{
    // const, because Rule 6.7.1 forbids a mutable local with static storage
    // duration outright — which leaves this as the compliant way to write the
    // case Rule 6.8.3 is being asked about.
    static const std::int8_t kept = 0;
    const std::int8_t*       here = nullptr;

    // The source outlives every automatic object, so nothing here can dangle.
    here  = &kept; //@ R302 R302
    given = &kept; //@ R302 R302
}
} // namespace corpus
