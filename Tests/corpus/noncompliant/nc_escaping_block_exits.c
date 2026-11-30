/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_escaping_block_exits.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) non-compliant: a nested block that ends in a return, but holds a jump
   that leaves it while the pointer outside it still holds the address -- a goto to a
   label in the pointer's own block, a break out of the loop around the block when the
   pointer is declared outside the loop, a continue that goes round that loop again, and
   a break out of a switch whose case declares the object. Each of these leaves the
   object's block and comes out where the copy is still there. */
#include <stddef.h>
#include <stdint.h>

static void consume(const int32_t* value);
static void consume(const int32_t* value)
{
    (void)value;
}

static int32_t goto_out(int32_t flag);
static int32_t goto_out(int32_t flag)
{
    const int32_t* p = NULL;

    {
        int32_t own = flag;

        p = &own;                            //@ R127
        if (flag > 3)
        {
            goto out;                        //@ R002
        }
        return *p;
    }
out:
    return (p != NULL) ? 1 : 0;
}

static int32_t break_out(int32_t count);
static int32_t break_out(int32_t count)
{
    const int32_t* p = NULL;

    while (count > 0)
    {
        int32_t step = count;

        p = &step;                           //@ R127
        if (step > 2)
        {
            break;
        }
        return 0;
    }

    return (p != NULL) ? 1 : 0;
}

static int32_t go_round(int32_t count);
static int32_t go_round(int32_t count)
{
    const int32_t* p     = NULL;
    int32_t        i     = 0;
    int32_t        total = 0;

    for (i = 0; i < count; ++i)
    {
        int32_t step = i;

        p = &step;                           //@ R127
        if (step < 2)
        {
            total += 1;
            continue;
        }
        return total;
    }

    return (p != NULL) ? total : 0;
}

static int32_t case_object(int32_t key);
static int32_t case_object(int32_t key)
{
    const int32_t* p = NULL;

    switch (key)
    {
        case 0:
        {
            int32_t own = key;

            p = &own;                        //@ R127
            consume(p);
            break;
        }
        default:
        {
            break;
        }
    }

    return (p != NULL) ? 1 : 0;
}

static int32_t escaping_block_exits(int32_t value);
static int32_t escaping_block_exits(int32_t value)
{
    return goto_out(value) + break_out(value) + go_round(value) + case_object(value);
}
