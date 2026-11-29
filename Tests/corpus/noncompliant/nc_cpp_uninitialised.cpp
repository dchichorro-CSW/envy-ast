/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_uninitialised.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 11.6.2 (R402).
********************************************************************************
*/

/*
 * R402 non-compliant — MISRA C++:2023 Rule 11.6.2. An object read before
 * anything has written to it. The C++ statement drops the "automatic storage
 * duration" that MISRA C Rule 9.1 carries, so the two share a detector and this
 * fixture covers the part both state: a local read on a path where nothing has
 * set it.
 *
 * A read of an indeterminate value is undefined behaviour rather than merely a
 * surprising number — the compiler is entitled to assume it does not happen, so
 * the code that follows may be optimised away entirely.
 */
#include <cstdint>

namespace corpus
{
std::int32_t read_before_set()
{
    std::int32_t value;                     //@ R401

    return value;                           //@ R402
}

std::int32_t self_initialised()
{
    std::int32_t value = value + 1;         //@ R402

    return value;
}

std::int32_t set_on_one_branch_only(bool taken)
{
    std::int32_t value;                     //@ R401

    if (taken)
    {
        value = 1;
        return value;
    }

    return value;                           //@ R402
}

// Compliant with Rule 11.6.2 and not with Rule 11.6.1: each object is written
// before it is read, but neither definition carries an initializer. R402 must stay
// silent on both, which is what these assert.
void fill(std::int32_t* out);

std::int32_t set_on_every_branch(bool taken)
{
    std::int32_t value;                     //@ R401

    if (taken)
    {
        value = 1;
    }
    else
    {
        value = -1;
    }

    return value;
}

std::int32_t written_through_a_pointer()
{
    std::int32_t value;                     //@ R401

    fill(&value);

    return value;
}
} // namespace corpus
