/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_escaping_block_no_exit.c
* Description: Compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) compliant: an address held outside a nested block, by a pointer the
   block cannot hand back to the rest of the function. Every path through each block
   below ends in a return -- an if with an else, a block of its own, a switch with a
   default whose cases all return -- or in a call to a function that does not return, or
   in a loop with no way out. The function's own objects then end with the block's, or
   control never gets past it, so nothing outlives what the block declared. Until
   2026-10-16 only a block whose last statement was itself a return was recognised, and
   each of these was reported. */
#include <stddef.h>
#include <stdint.h>

static _Noreturn void halt(void);
static _Noreturn void halt(void)
{
    for (;;)
    {
    }
}

static int32_t if_and_else(int32_t flag);
static int32_t if_and_else(int32_t flag)
{
    const int32_t* p = NULL;

    if (flag > 0)
    {
        int32_t own = flag;

        p = &own;
        if (*p > 2)
        {
            return 1;
        }
        else
        {
            return 2;
        }
    }

    return 0;
}

static int32_t inner_block(int32_t flag);
static int32_t inner_block(int32_t flag)
{
    const int32_t* p = NULL;

    if (flag > 0)
    {
        int32_t own = flag;

        p = &own;
        {
            return *p;
        }
    }

    return 0;
}

static int32_t every_case(int32_t key);
static int32_t every_case(int32_t key)
{
    const int32_t* p = NULL;

    {
        int32_t doubled = key * 2;

        p = &doubled;
        switch (key)
        {
            case 0:
            {
                return 0;
            }
            default:
            {
                return *p;
            }
        }
    }
}

static int32_t never_returns(int32_t code);
static int32_t never_returns(int32_t code)
{
    const int32_t* p = NULL;

    if (code != 0)
    {
        int32_t kept = code;

        p = &kept;
        if (*p < 0)
        {
            kept = 0;
        }
        halt();
    }

    return code;
}

static int32_t endless(int32_t code);
static int32_t endless(int32_t code)
{
    const int32_t* p = NULL;

    if (code != 0)
    {
        int32_t kept = code;

        p = &kept;
        for (;;)
        {
            kept = *p + 1;
        }
    }

    return code;
}

static int32_t escaping_block_no_exit(int32_t value);
static int32_t escaping_block_no_exit(int32_t value)
{
    return if_and_else(value) + inner_block(value) + every_case(value) +
           never_returns(0) + endless(0);
}
