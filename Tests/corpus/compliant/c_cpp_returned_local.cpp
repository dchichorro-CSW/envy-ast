/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_returned_local.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 compliant — MISRA C++:2023 Rule 6.8.2. Every function here hands back
 * something that is still alive after it returns.
 *
 * Three of these cases are the ones a detector has to get right rather than the
 * obvious ones, and each is the standard's own:
 *
 *   - a reference parameter designates storage the *caller* owns, so returning
 *     it is correct and the rule says so explicitly;
 *   - a static local outlives every call, so its address is fine; and
 *   - a throw the function catches itself never leaves the frame, so it is not a
 *     return — asserted in the non-compliant file, because throwing a pointer
 *     breaches Rule 18.1.1 regardless.
 *
 * The standard's fourth, a local pointer variable loaded with an address and then
 * returned, is compliant *with this rule*: following a pointer's value is
 * precisely the analysis Rule 6.8.2 was carved out to avoid, and the undecidable
 * Rule 6.8.1 is what covers it. Since R341 reports that shape it is pinned, R342
 * silent beside it, in nc_cpp_lifetime_returned_dangling.cpp, not here.
 */
#include <cstdint>

namespace corpus
{
    std::int32_t& reference_parameter_returned(std::int32_t& x)
    {
        return x;
    }

    const std::int32_t& const_reference_parameter_returned(const std::int32_t& x)
    {
        return x;
    }

    const std::int32_t* address_of_a_static_local()
    {
        // const, because Rule 6.7.1 forbids a mutable local with static storage
        // duration outright — which leaves this as the compliant way to write the
        // case Rule 6.8.2 is being asked about.
        static const std::int32_t x = 0;

        return &x;
    }

    std::int32_t value_of_a_local()
    {
        const std::int32_t x = 99;

        return x;
    }

    auto lambda_capturing_by_value()
    {
        const std::int32_t x = 42;

        return [x]() { return x; };
    }

    std::int32_t* address_of_a_pointed_object(std::int32_t* given)
    {
        return &given[1];
    }
} // namespace corpus
