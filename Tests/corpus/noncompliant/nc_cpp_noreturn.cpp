/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_noreturn.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 9.6.4 (R389).
********************************************************************************
*/

/*
 * R389 non-compliant — MISRA C++:2023 Rule 9.6.4. A function declared
 * [[noreturn]] that can still return to its caller. Doing so is undefined
 * behaviour: the caller has been told there is no return path and may have been
 * compiled on that basis, so there is no code for control to come back to.
 *
 * The rule is judged on the function alone, never on how it happens to be
 * called: a bool parameter is treated as though it could be either value, even
 * where every call in the program passes one of them.
 */
#include <cstdint>
#include <cstdlib>
#include <stdexcept>

namespace corpus
{
[[noreturn]] void only_sometimes_throws(bool fail)   //@ R389
{
    if (fail)
    {
        throw std::runtime_error("failed");
    }
}

[[noreturn]] void loop_with_a_way_out(std::int32_t limit)  //@ R389
{
    for (std::int32_t i = 0; i < limit; ++i)
    {
        // The loop ends when the counter reaches the limit, and then so does the
        // function.
    }
}

[[noreturn]] void returns_outright()                 //@ R389
{
    return;
}
} // namespace corpus
