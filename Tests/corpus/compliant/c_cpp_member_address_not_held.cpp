/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_member_address_not_held.cpp
* Description: Compliant case for MISRA C++:2023 Rules 6.8.3 and 6.8.2 (R343, R342).
********************************************************************************
*/

/*
 * R343 and R342 compliant — MISRA C++:2023 Rules 6.8.3 and 6.8.2, the address of a member
 * named through a local object where the member is no part of that object's storage: a
 * reference member, which designates what it was bound to, and a static data member,
 * which every object of the class shares. Stored where it outlives the local, or
 * returned, the address still leads to a live object. Each was reported until 2026-10-22.
 */
#include <cstdint>

namespace corpus
{
    struct Holder
    {
        std::int32_t& target;
    };

    struct Counted
    {
        static std::int32_t total; //@ R340
        std::int32_t        own = 0;
    };

    struct Slot
    {
        static std::int32_t* kept; //@ R340
    };

    void reference_member_stored_through_a_parameter(std::int32_t** out, std::int32_t& given)
    {
        const Holder holder{ given };

        *out = &holder.target;
    }

    void static_member_stored_through_a_parameter(std::int32_t** out)
    {
        const Counted local{};

        *out = &local.total;
    }

    void reference_member_stored_in_a_static(std::int32_t& given)
    {
        const Holder holder{ given };

        Slot::kept = &holder.target;
    }

    void static_member_stored_in_a_static()
    {
        const Counted local{};

        Slot::kept = &local.total;
    }

    std::int32_t* reference_member_returned(std::int32_t& given)
    {
        const Holder holder{ given };

        return &holder.target;
    }
} // namespace corpus
