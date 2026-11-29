/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_escaping_block_completes.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) non-compliant: a nested block that some path completes, coming out where
   the pointer outside it still holds the address of the block's object. An if with no
   else, a switch with no default or with a break of its own, and a loop with a break
   each let control run past what looks like the block's last word; and a pointer
   declared by a for statement lives on through every pass of its body. */
#include <stddef.h>
#include <stdint.h>

static int32_t if_without_else(int32_t flag);
static int32_t if_without_else(int32_t flag)
{
    const int32_t* p = NULL;

    {
        int32_t own = flag;

        p = &own;                            //@ R127
        if (flag > 0)
        {
            return *p;
        }
    }

    return (p != NULL) ? 1 : 0;
}

static int32_t switch_without_default(int32_t key);
static int32_t switch_without_default(int32_t key)
{
    const int32_t* p = NULL;

    {
        int32_t own = key;

        p = &own;                            //@ R127
        switch (key)                         //@ R011
        {
            case 0:
            {
                return 0;
            }
            case 1:
            {
                return *p;
            }
        }
    }

    return (p != NULL) ? 1 : 0;
}

static int32_t switch_with_break(int32_t key);
static int32_t switch_with_break(int32_t key)
{
    const int32_t* p = NULL;

    {
        int32_t own = key;

        p = &own;                            //@ R127
        switch (key)
        {
            case 0:
            {
                break;
            }
            default:
            {
                return *p;
            }
        }
    }

    return (p != NULL) ? 1 : 0;
}

static int32_t loop_with_break(int32_t start);
static int32_t loop_with_break(int32_t start)
{
    const int32_t* p = NULL;

    {
        int32_t own = start;

        p = &own;                            //@ R127
        for (;;)
        {
            if (own > 3)
            {
                break;
            }
            own += 1;
        }
    }

    return (p != NULL) ? 1 : 0;
}

static int32_t declared_by_for(void);
static int32_t declared_by_for(void)
{
    int32_t passes = 0;

    for (const int32_t* p = NULL; passes < 2; ++passes)     //@ R028
    {
        int32_t own = passes;

        p = &own;                            //@ R127
    }

    return passes;
}

static int32_t escaping_block_completes(int32_t value);
static int32_t escaping_block_completes(int32_t value)
{
    return if_without_else(value) + switch_without_default(value) +
           switch_with_break(value) + loop_with_break(value) + declared_by_for();
}
