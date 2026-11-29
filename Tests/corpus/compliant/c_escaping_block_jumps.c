/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_escaping_block_jumps.c
* Description: Compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) compliant: jumps that leave a nested block without leaving its address
   behind. A break out of the loop whose body declares the pointer, and a continue that
   ends that body's pass, end the pointer together with the object it holds; a goto to a
   label inside the block does not leave the block at all, and one to a label past the
   end of the pointer's own block ends both; and a break taken by a loop or a switch
   inside the block stays inside it. Until 2026-10-16 any goto in such a block, and any
   break or continue that left it, made the block's address count as escaping. */
#include <stddef.h>
#include <stdint.h>

static void consume(const int32_t* value);
static void consume(const int32_t* value)
{
    (void)value;
}

static void break_ends_both(int32_t count);
static void break_ends_both(int32_t count)
{
    while (count > 0)
    {
        const int32_t* p = NULL;

        {
            int32_t step = count;

            p = &step;
            consume(p);
            break;
        }
    }
}

static void continue_ends_both(int32_t count);
static void continue_ends_both(int32_t count)
{
    int32_t i = 0;

    for (i = 0; i < count; ++i)
    {
        const int32_t* p = NULL;

        {
            int32_t step = i;

            p = &step;
            consume(p);
            continue;
        }
    }
}

static int32_t jump_within(int32_t flag);
static int32_t jump_within(int32_t flag)
{
    const int32_t* p = NULL;

    {
        int32_t own = flag;

        p = &own;
        if (flag > 3)
        {
            goto skip;                       //@ R002
        }
        consume(p);
    skip:
        return *p;
    }
}

static int32_t jump_past_holder(int32_t flag);
static int32_t jump_past_holder(int32_t flag)
{
    int32_t result = 0;

    {
        const int32_t* p = NULL;

        {
            int32_t own = flag;

            p = &own;
            consume(p);
            if (flag > 0)
            {
                goto done;                   //@ R002
            }
            return 1;
        }
    }
done:
    result = 2;

    return result;
}

static int32_t inner_break(int32_t limit);
static int32_t inner_break(int32_t limit)
{
    const int32_t* p = NULL;

    {
        int32_t own   = limit;
        int32_t index = 0;

        p = &own;
        for (index = 0; index < 4; ++index)
        {
            if (index == *p)
            {
                break;
            }
        }
        switch (index)
        {
            case 0:
            {
                own = 1;
                break;
            }
            default:
            {
                break;
            }
        }
        return *p;
    }
}

static int32_t escaping_block_jumps(int32_t value);
static int32_t escaping_block_jumps(int32_t value)
{
    break_ends_both(value);
    continue_ends_both(value);

    return jump_within(value) + jump_past_holder(value) + inner_break(value);
}
