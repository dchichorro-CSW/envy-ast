/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_escaping_through_parameter.c
* Description: Compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) compliant: stores through a pointer parameter that leave nothing dangling,
   and a parameter that no longer addresses the caller's object. An address of an object
   with static storage duration outlives every caller, a pointer value passed in is the
   caller's own, and once the function points its parameter at one of its own locals the
   store goes there and dies with the call. A store through a local pointer reaches an
   object these lines cannot see, and nothing is claimed about it. */
#include <stddef.h>
#include <stdint.h>

static int32_t g_value;

static void static_address(int32_t** out);
static void static_address(int32_t** out)
{
    *out = &g_value;
}

static void passed_on(int32_t** out, int32_t* given);
static void passed_on(int32_t** out, int32_t* given)
{
    *out = given;
}

static int32_t retargeted(int32_t** out);
static int32_t retargeted(int32_t** out)
{
    int32_t* local_slot = NULL;
    int32_t  value      = 3;

    out  = &local_slot;                      //@ R021
    *out = &value;

    return *local_slot;
}

static int32_t through_local_pointer(void);
static int32_t through_local_pointer(void)
{
    int32_t*  slot  = NULL;
    int32_t** where = &slot;
    int32_t   value = 4;

    *where = &value;

    return *slot;
}

static void element_of_caller(int32_t* out, int32_t index);
static void element_of_caller(int32_t* out, int32_t index)
{
    out[index] = 0;
}
