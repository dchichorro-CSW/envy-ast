/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ref_address_escapes.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1's second exception reached through an
 * address: the address of a reference parameter is handed on where a write through it
 * cannot be ruled out -- returned as a pointer to non-const, stored in a pointer to
 * non-const outside the function, or passed to a parameter through which it can be
 * written. The address is followed to where it lands since 2026-10-18, as a pointer
 * parameter's value always was. Each function taking a reference stands beside its
 * twin taking a pointer, and neither is reported.
 */
#include <cstdint>

namespace corpus
{
struct Holder
{
    std::uint32_t size;
};

struct Registry
{
    Holder* current;
};

void store(Holder** slot, Holder* holder);
void store(Holder** slot, Holder* holder)
{
    *slot = holder;
}

Holder* handle_ref(Holder& holder)
{
    return &holder;
}

Holder* handle_ptr(Holder* holder)
{
    return holder;
}

void enrol_ref(Registry& registry, Holder& holder)
{
    registry.current = &holder;
}

void enrol_ptr(Registry& registry, Holder* holder)
{
    registry.current = holder;
}

void slot_ref(Holder** slot, Holder& holder)
{
    store(slot, &holder);
}

void slot_ptr(Holder** slot, Holder* holder)
{
    store(slot, holder);
}
} // namespace corpus
