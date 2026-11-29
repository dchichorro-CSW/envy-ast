/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ref_address_reads.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1: the address of a reference parameter, or
 * of a part of the object it refers to, lands only in a pointer to const -- a local, a
 * parameter, an element's address -- so nothing can be written through it and the target
 * could be const. Since 2026-10-18 the address is followed to where it lands, as a pointer
 * parameter's value always was; until then any address of the object counted as a
 * modification, its own type never being a pointer to const, and the first of each pair was
 * not reported. Each function taking a reference stands beside its twin taking a pointer,
 * and both are reported.
 */
#include <cstdint>

namespace corpus
{
struct Holder
{
    std::uint32_t size;
    std::uint8_t  bytes[4];
};

std::uint32_t peek(const Holder* holder);
std::uint32_t peek(const Holder* holder)
{
    return holder->size;
}

std::uint32_t view_ref(Holder& holder)          //@ R392
{
    const Holder* view = &holder;

    return view->size;
}

std::uint32_t view_ptr(Holder* holder)          //@ R392
{
    const Holder* view = holder;

    return view->size;
}

std::uint32_t pass_ref(Holder& holder)          //@ R392
{
    return peek(&holder);
}

std::uint32_t pass_ptr(Holder* holder)          //@ R392
{
    return peek(holder);
}

std::uint8_t element_ref(Holder& holder)        //@ R392
{
    const std::uint8_t* first = &holder.bytes[0];

    return *first;
}

std::uint8_t element_ptr(Holder* holder)        //@ R392
{
    const std::uint8_t* first = &holder->bytes[0];

    return *first;
}
} // namespace corpus
