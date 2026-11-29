/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_escaping_address_atomic.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.3 (R343).
********************************************************************************
*/

// R343 (MISRA C++ Rule 6.8.3) non-compliant: the address of a local stored in an atomic
// pointer that outlives it, written with Clang's C11 '_Atomic' accepted in C++ -- a namespace
// variable '_Atomic( std::int32_t * )', one 'std::int32_t *_Atomic', a member of a static
// structure, the caller's atomic pointer through a reference parameter and an array that
// decays. The address is converted to the atomic type on the way (CK_NonAtomicToAtomic) and
// is still the address, so each is the rule's; R343 once lost every one of them. Beside each
// store, the same address converted to an atomic truth value, which hands on no address and
// carries Rule 7.0.2's finding alone -- Rule 7.0.1 is not asked of the bool stored into its
// atomic form, which is still a bool.
#include <cstdint>

namespace corpus
{
    struct Holder
    {
        _Atomic(std::int32_t*) kept;
        _Atomic(bool)          ready;
    };

    _Atomic(std::int32_t*) g_atomic;   //@ R340
    std::int32_t* _Atomic g_qualified; //@ R340
    Holder        g_holder;            //@ R340
    _Atomic(bool) g_flag;              //@ R340

    void stored_in_atomics()
    {
        std::int32_t value = 0;

        g_atomic    = &value; //@ R343
        g_qualified = &value; //@ R343
        g_flag      = &value; //@ R348
    }

    void stored_in_a_member()
    {
        std::int32_t value = 0;

        g_holder.kept  = &value; //@ R343
        g_holder.ready = &value; //@ R348
    }

    void stored_in_the_callers(_Atomic(std::int32_t*)& out, _Atomic(bool)& seen)
    {
        std::int32_t values[2] = { 0, 0 }; //@ R399

        out  = values; //@ R343
        seen = values; //@ R348
    }
} // namespace corpus
