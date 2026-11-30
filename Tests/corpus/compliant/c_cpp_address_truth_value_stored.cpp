/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_address_truth_value_stored.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.3 (R343).
********************************************************************************
*/

/*
 * R343 compliant — MISRA C++:2023 Rule 6.8.3, the address of a local converted to bool and
 * stored where it outlives the local: in a static flag, in a member of a static object, in
 * the caller's flag through a pointer and through a reference parameter, in a member of the
 * object a member function is called on, and in a flag of an enclosing scope. A truth value
 * is stored, not the address: each was reported until 2026-10-22, through the walk C's Rule
 * 18.6 shares (the user's answer of that day for that rule). Rule 7.0.2's finding, a
 * conversion to bool, stands beside each.
 */
#include <cstdint>

namespace corpus
{
    struct Status
    {
        bool ready = false;
    };

    bool   g_flag   = false; //@ R340
    Status g_status = {};    //@ R340

    void stored_in_a_static_flag()
    {
        std::int32_t value = 0;

        g_flag = &value; //@ R348
    }

    void stored_in_a_static_member()
    {
        std::int32_t value = 0;

        g_status.ready = &value; //@ R348
    }

    void stored_through_a_pointer(bool* out)
    {
        std::int32_t value = 0;

        *out = &value; //@ R348
    }

    void stored_through_a_reference(bool& out)
    {
        std::int32_t value = 0;

        out = &value; //@ R348
    }

    struct Watcher
    {
        bool seen = false;

        void note()
        {
            std::int32_t value = 0;

            seen = &value; //@ R348
        }
    };

    bool stored_in_an_enclosing_flag(bool first)
    {
        bool seen = false;

        if (first)
        {
            std::int32_t value = 0;

            seen = &value; //@ R348
        }

        return seen;
    }
} // namespace corpus
