/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_language_extensions.c
* Description: Compliant case for MISRA C:2025 Dir 1.2 (R202).
********************************************************************************
*/

/* R202 (Dir 1.2) compliant: nothing here needs anything the C Standard does not define.

   The last two are the shapes that must stay silent. A C11 keyword is not an extension
   however much it looks like one, and a library facility that *expands* to a compiler
   builtin is the implementation doing its job — 'va_start' arrives in the tree as
   __builtin_va_start, and reporting it would report every conforming use of <stdarg.h>. */

#include <stdarg.h> //@ R015
#include <stdint.h>

static uint8_t s_buffer[16];

struct Plain
{
    uint8_t  tag;
    uint32_t value;
};

static int32_t twice(int32_t value);
static int32_t twice(int32_t value)
{
    const int32_t doubled = value * 2;

    return doubled;
}

static int32_t classify(int32_t value);
static int32_t classify(int32_t value)
{
    int32_t result = 0;

    switch (value)
    {
        case 1:
        case 2:
        case 3:
            result = 1;
            break;

        default:
            result = 0;
            break;
    }

    return result;
}

/* _Alignas and _Noreturn are the Standard's own keywords, not extensions. */
static _Alignas(4) uint8_t s_aligned[16];

static _Noreturn void stop(void);
static _Noreturn void stop(void)
{
    for (;;)
    {
    }
}

/* The <stdarg.h> facilities expand to builtins; R015 (17.1) is the rule that speaks
   about them, and it does. */
static int32_t sum(int32_t count, ...);
static int32_t sum(int32_t count, ...)
{
    va_list arguments;                      //@ R015
    int32_t total = 0;
    int32_t index = 0;

    va_start(arguments, count);             //@ R015

    for (index = 0; index < count; index++)
    {
        total += va_arg(arguments, int32_t);    //@ R015
    }

    va_end(arguments);                      //@ R015

    return total + (int32_t)s_buffer[0] + (int32_t)s_aligned[0];
}
