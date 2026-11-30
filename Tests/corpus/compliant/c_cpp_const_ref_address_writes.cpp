/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ref_address_writes.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1's second and third exceptions reached through
 * an address: the address of a reference parameter, or of a part of the object it refers to,
 * lands in a pointer to non-const that is written through, or is handed to a parameter that
 * is one. The address is followed to where it lands since 2026-10-18, as a pointer
 * parameter's value always was; each of these counted as a modification before as well, and
 * still does. Each function taking a reference stands beside its twin taking a pointer, and
 * neither is reported.
 */
#include <cstdint>

namespace corpus
{
struct Holder
{
    std::uint32_t size;
    std::uint8_t  bytes[4];
};

void reset(Holder* holder);
void reset(Holder* holder)
{
    holder->size = 0U;
}

void edit_ref(Holder& holder)
{
    Holder* edit = &holder;

    edit->size = 1U;
}

void edit_ptr(Holder* holder)
{
    Holder* edit = holder;

    edit->size = 1U;
}

void pass_ref(Holder& holder)
{
    reset(&holder);
}

void pass_ptr(Holder* holder)
{
    reset(holder);
}

void element_ref(Holder& holder)
{
    std::uint8_t* first = &holder.bytes[0];

    *first = 2U;
}

void element_ptr(Holder* holder)
{
    std::uint8_t* first = &holder->bytes[0];

    *first = 2U;
}
} // namespace corpus
