/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_reserved_underscore_parameters.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.10 (R072).
********************************************************************************
*/

/* R072 (Rule 5.10) non-compliant: parameters whose names begin with an underscore -- of
   a definition, of a prototype, of a function type -- and an object a project macro
   declares in the block it expands into, the hygiene idiom of a vendor HAL's macros.
   None is at file scope; MISRA's underscore case has no scope, and the user took MISRA's
   reading on 2026-10-17. */
#include <stdbool.h>
#include <stdint.h>

typedef void (*notify_t)(int32_t _arg);     //@ R072

#define SWAP_U32(a, b)                \
    do                                \
    {                                 \
        uint32_t _tmp = (a);          \
        (a)           = (b);          \
        (b)           = _tmp;         \
    } while (false)

static int32_t scaled(int32_t _value, int32_t factor);     //@ R072
static int32_t scaled(int32_t _value, int32_t factor)      //@ R072
{
    return _value * factor;
}

static uint32_t swapped(uint32_t first, uint32_t second);
static uint32_t swapped(uint32_t first, uint32_t second)
{
    uint32_t x = first;
    uint32_t y = second;

    SWAP_U32(x, y);                         //@ R072

    return x - y;
}

static void run(notify_t notify);
static void run(notify_t notify)
{
    notify(scaled(1, 2));
}
