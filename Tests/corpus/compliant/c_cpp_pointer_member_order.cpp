/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pointer_member_order.cpp
* Description: Compliant case for MISRA C++:2023 Rule 8.9.1 (R374).
********************************************************************************
*/

// R374 (C++ 8.9.1) compliant: pointers into one array member of an object, compared.
// Two elements of one array -- including the one past its end -- may be ordered, whether
// the array is named through the object or through 'this', and std::less orders any two
// pointers totally, so it is the compliant way to order members. A member reached
// through a pointer other than 'this' belongs to an object the tree does not name, and
// nothing is claimed about it.
#include <cstdint>
#include <functional>

namespace corpus
{
    struct Window
    {
        std::int32_t head;
        std::int32_t slots[8];

        bool inside(const std::int32_t* cursor) const
        {
            const std::int32_t* last = &slots[7];

            return (cursor >= &slots[0]) && (cursor < last);
        }
    };

    bool elements_of_one_member(const Window& w)
    {
        Window              x{};
        const std::int32_t* start = &x.slots[1];
        const std::int32_t* end   = x.slots + 8;

        return (start < end) && w.inside(start);
    }

    bool ordered_by_less()
    {
        Window x{};

        return std::less<const std::int32_t*>{}(&x.head, &x.slots[0]);
    }

    bool through_pointers(const Window* left, const Window* right)
    {
        return &left->head < &right->head;
    }
} // namespace corpus
