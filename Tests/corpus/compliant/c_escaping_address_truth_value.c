/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_escaping_address_truth_value.c
* Description: Compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) compliant: the address of a local converted to a truth value, which is
   what leaves -- returned as a bool, as a _Bool, or as an array that decays first, and
   stored in a static flag, in a member of a static structure, in the caller's flag
   through a pointer parameter, and in a flag of an enclosing block. No address is copied
   anywhere: each was reported until 2026-10-22, as though the address itself had left
   (the user's answer of that day). Rule 11.11's finding, a pointer tested by its
   conversion to a Boolean, stands beside each. */
#include <stdbool.h>
#include <stdint.h>

struct status
{
    bool ready;
};

static bool          g_flag;
static struct status g_status;

static bool returned_as_bool(void);
static bool returned_as_bool(void)
{
    int32_t value = 0;

    return &value; //@ R113
}

static _Bool returned_as_underlying_bool(void);
static _Bool returned_as_underlying_bool(void)
{
    int32_t value = 0;

    return &value; //@ R113
}

static bool array_returned_as_bool(void);
static bool array_returned_as_bool(void)
{
    int32_t values[2] = { 0, 0 };

    return values; //@ R113
}

static void stored_in_a_static_flag(void);
static void stored_in_a_static_flag(void)
{
    int32_t value = 0;

    g_flag = &value; //@ R113
}

static void stored_in_a_static_member(void);
static void stored_in_a_static_member(void)
{
    int32_t value = 0;

    g_status.ready = &value; //@ R113
}

static void stored_in_the_callers_flag(bool* out);
static void stored_in_the_callers_flag(bool* out)
{
    int32_t value = 0;

    *out = &value; //@ R113
}

static bool stored_in_an_enclosing_flag(void);
static bool stored_in_an_enclosing_flag(void)
{
    bool seen = false;

    {
        int32_t value = 0;

        seen = &value; //@ R113
    }

    return seen;
}
