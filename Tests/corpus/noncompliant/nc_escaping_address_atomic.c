/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_escaping_address_atomic.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) non-compliant: the address of a local stored in, or returned as, an atomic
   pointer, which holds the address as a plain pointer does -- a static '_Atomic( int32_t * )',
   a static 'int32_t *_Atomic', a member of a static structure, the caller's atomic pointer
   through a parameter, a static local (the standard's own shape, written atomically), an array
   that decays, and a return under an atomic pointer type. Each store sits beside the same
   address converted to an atomic truth value, which hands on no address and carries only Rule
   11.11's finding. The address is converted to the atomic type on the way
   (CK_NonAtomicToAtomic), and R127 lost every one of these shapes on 2026-10-22, between batch
   B22 and its review. */
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>

typedef _Atomic(int32_t*) atomic_pointer;

struct holder
{
    atomic_pointer kept;
    _Atomic _Bool  ready;
};

static _Atomic(int32_t*) g_atomic;
static int32_t* _Atomic g_qualified;
static struct holder g_holder;
static atomic_bool   g_flag;

static void stored_in_atomic_statics(void);
static void stored_in_atomic_statics(void)
{
    int32_t value = 0;

    g_atomic    = &value; //@ R127
    g_qualified = &value; //@ R127
    g_flag      = &value; //@ R113
}

static void stored_in_a_static_member(void);
static void stored_in_a_static_member(void)
{
    int32_t value = 0;

    g_holder.kept  = &value; //@ R127
    g_holder.ready = &value; //@ R113
}

static void stored_in_the_callers(atomic_pointer* out, _Atomic _Bool* seen);
static void stored_in_the_callers(atomic_pointer* out, _Atomic _Bool* seen)
{
    int32_t values[2] = { 0, 0 };

    *out  = values; //@ R127
    *seen = values; //@ R113
}

static void stored_in_a_static_local(void);
static void stored_in_a_static_local(void)
{
    static atomic_pointer kept;
    int32_t               value = 0;

    kept = &value; //@ R127
}

static int32_t* _Atomic returned_atomically(void);
static int32_t* _Atomic returned_atomically(void)
{
    int32_t value = 0;

    return &value; //@ R127
}
