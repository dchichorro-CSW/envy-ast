/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_escaping_block_scope_end.c
* Description: Compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) compliant: a nested block that completes straight into the end of the
   pointer's own scope. When the block is the last thing in the loop body, the inner
   block or the function body that declares the pointer -- directly, or as a branch of
   the last if -- nothing runs between the end of the object and the end of the pointer
   holding its address, so the copy never outlives the object it addresses. */
#include <stddef.h>
#include <stdint.h>

static void consume(const int32_t* value);
static void consume(const int32_t* value)
{
    (void)value;
}

static void last_in_loop_body(int32_t count);
static void last_in_loop_body(int32_t count)
{
    int32_t i = 0;

    for (i = 0; i < count; ++i)
    {
        const int32_t* p = NULL;

        {
            int32_t step = i;

            p = &step;
            consume(p);
        }
    }
}

static void last_in_function(int32_t flag);
static void last_in_function(int32_t flag)
{
    const int32_t* p = NULL;

    if (flag > 0)
    {
        int32_t own = flag;

        p = &own;
        consume(p);
    }
}

static void last_in_holder_block(int32_t flag);
static void last_in_holder_block(int32_t flag)
{
    consume(NULL);
    {
        const int32_t* p = NULL;

        if (flag > 0)
        {
            int32_t own = flag;

            p = &own;
            consume(p);
        }
        else
        {
            int32_t other = -flag;

            p = &other;
            consume(p);
        }
    }
    consume(NULL);
}

static void escaping_block_scope_end(int32_t value);
static void escaping_block_scope_end(int32_t value)
{
    last_in_loop_body(value);
    last_in_function(value);
    last_in_holder_block(value);
}
