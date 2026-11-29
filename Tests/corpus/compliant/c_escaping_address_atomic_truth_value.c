/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_escaping_address_atomic_truth_value.c
* Description: Compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) compliant: the address of a local converted to an atomic truth value, which is
   what is stored or returned -- an 'atomic_bool' static, an '_Atomic _Bool' member of a
   static structure, the caller's atomic flag through a parameter, a flag of an enclosing
   block, an array that decays first, and a return under an atomic Boolean type. The
   '_Atomic' qualifier is looked through as the address is converted: no address is copied
   anywhere, and R127 reported each of these until that day. Rule 11.11's finding, a pointer
   tested by its conversion to a Boolean, stands beside each. */
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>

struct status
{
    _Atomic _Bool ready;
};

static atomic_bool   g_flag;
static struct status g_status;

static void stored_in_an_atomic_flag(void);
static void stored_in_an_atomic_flag(void)
{
    int32_t value = 0;

    g_flag = &value; //@ R113
}

static void stored_in_an_atomic_member(void);
static void stored_in_an_atomic_member(void)
{
    int32_t values[2] = { 0, 0 };

    g_status.ready = values; //@ R113
}

static void stored_in_the_callers_flag(_Atomic _Bool* out);
static void stored_in_the_callers_flag(_Atomic _Bool* out)
{
    int32_t value = 0;

    *out = &value; //@ R113
}

static bool stored_in_an_enclosing_flag(void);
static bool stored_in_an_enclosing_flag(void)
{
    atomic_bool seen = false;

    {
        int32_t value = 0;

        seen = &value; //@ R113
    }

    return seen;
}

static _Atomic _Bool returned_as_an_atomic_flag(void);
static _Atomic _Bool returned_as_an_atomic_flag(void)
{
    int32_t value = 0;

    return &value; //@ R113
}
