/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ref_address_compares.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1: the address of a reference parameter is
 * only compared, or converted explicitly to a pointer to const, so nothing is written
 * through it and the target could be const. The address is followed to where it lands since
 * 2026-10-18, and until then the first of each pair was not reported. Each function taking
 * references stands beside its twin taking pointers, and both are reported.
 */
#include <cstdint>

namespace corpus
{
struct Holder
{
    std::uint32_t size;
};

bool same_ref(Holder& first, Holder& second)                    //@ R392 R392
{
    return &first == &second;
}

bool same_ptr(Holder* first, Holder* second)                    //@ R392 R392
{
    return first == second;
}

const void* erased_ref(Holder& holder)                          //@ R392
{
    return static_cast<const void*>(&holder);
}

const void* erased_ptr(Holder* holder)                          //@ R392
{
    return static_cast<const void*>(holder);
}

bool ordered_ref(Holder& holder, const Holder* bound)           //@ R392
{
    return &holder < bound;
}

bool ordered_ptr(Holder* holder, const Holder* bound)           //@ R392
{
    return holder < bound;
}
} // namespace corpus
