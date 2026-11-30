/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unwritten_aggregate.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 11.6.2 (R402).
********************************************************************************
*/

/*
 * R402 - MISRA C++:2023 Rule 11.6.2, the element-and-member clause in C++.
 *
 * Both standards state it and neither was implemented. The C++ statement is
 * wider than C's in one respect -- it drops "with automatic storage duration",
 * and that dynamic-storage half is still not answered, because no per-function
 * graph knows what a new-expression left behind.
 *
 * A class with a trivial default constructor leaves its members indeterminate
 * exactly as a C structure does. Which predicate answers "trivial" was measured
 * rather than reasoned: `isPOD` and `isTrivial` BOTH say no for shapes that are
 * genuinely indeterminate -- a record with mixed access, or one carrying only a
 * destructor -- so neither of them is the test.
 */
#include <cstdint>

namespace corpus
{
    struct Plain
    {
        std::int32_t first;
        std::int32_t second;
    };

    /* Not POD: the members have different access. Still trivially default
       constructed, so its members are still indeterminate. */
    struct MixedAccess //@ R414 R420 R420
    {
        std::int32_t open;

    private:
        std::int32_t closed;
    };

    /* Neither POD nor trivial, because of the destructor -- and still trivially
       default constructed. */
    struct WithDestructor
    {
        ~WithDestructor() //@ R415
        {
        }

        std::int32_t held;
    };

    std::int32_t read_member()
    {
        Plain held; //@ R420

        return held.first; //@ R402
    }

    std::int32_t read_element()
    {
        Plain held[4]; //@ R399 R420

        return held[1].second; //@ R402
    }

    std::int32_t read_mixed_access()
    {
        MixedAccess held;

        return held.open; //@ R402
    }

    std::int32_t read_with_destructor()
    {
        WithDestructor held; //@ R420

        return held.held; //@ R402
    }
} // namespace corpus
