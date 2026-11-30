/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pointer_this_member.cpp
* Description: Compliant case for MISRA C++:2023 Rules 8.9.1 and 8.7.2 (R374, R373).
********************************************************************************
*/

// R374 and R373 (C++ 8.9.1, 8.7.2) compliant: two pointers into one array member of the
// object a member function was called on. Both name the same member of '*this' --
// implicitly, through 'this->', or as the member's own decayed address -- so they are
// elements of one array, and ordering or subtracting them is defined. Only two
// DIFFERENT members of '*this' are outside the rule (nc_cpp_pointer_member_order.cpp).
#include <cstddef>
#include <cstdint>

namespace corpus
{
    struct Window
    {
        std::int32_t head;
        std::int32_t slots[8];

        bool first_before_last() const
        {
            return &slots[0] < &slots[7];
        }

        bool through_this() const
        {
            return (this->slots + 2) > &slots[1];
        }

        std::ptrdiff_t span() const
        {
            const std::int32_t* start = slots;

            return &this->slots[6] - start;
        }
    };

    bool use_window()
    {
        const Window w{};

        return w.first_before_last() && w.through_this() && (w.span() > 0);
    }
} // namespace corpus
