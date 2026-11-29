/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_escaping_nested_block.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) non-compliant: an address stored where it outlives its object, in two
   shapes the rule names and the detector had not reached. A member, or an element, of an
   object with static storage duration is that object's storage, so it outlives every
   local. And an object declared in a nested block ceases to exist when the block ends,
   while a pointer declared outside the block goes on holding its address -- whether the
   block is left by reaching its end, by a break out of a loop, or by going round again. */
#include <stddef.h>
#include <stdint.h>

struct holder
{
    int32_t* current;
    int32_t* history[2];
};

static struct holder g_holder;
static int32_t*      g_table[4];

static void static_member(void);
static void static_member(void)
{
    int32_t value = 0;

    g_holder.current = &value;               //@ R127
    g_holder.history[1] = &value;            //@ R127
    g_table[2] = &value;                     //@ R127
}

static int32_t inner_block(void);
static int32_t inner_block(void)
{
    const int32_t* p      = NULL;
    int32_t        result = 0;

    {
        int32_t local = 1;

        p = &local;                          //@ R127
        result = *p;
    }

    return result;
}

static int32_t loop_body(int32_t count);
static int32_t loop_body(int32_t count)
{
    const int32_t* last  = NULL;
    int32_t        total = 0;
    int32_t        i     = 0;

    for (i = 0; i < count; ++i)
    {
        int32_t step = i;

        last = &step;                        //@ R127
        total += *last;
        if (total > 10)
        {
            break;
        }
    }

    return total;
}

static int32_t repeated_body(int32_t count);
static int32_t repeated_body(int32_t count)
{
    const int32_t* seen  = NULL;
    int32_t        total = 0;

    do
    {
        int32_t step = count - total;

        seen = &step;                        //@ R127
        total += 1;
    } while ((total < count) && (*seen > 0));

    return total;
}
