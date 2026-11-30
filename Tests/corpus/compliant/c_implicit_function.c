/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_implicit_function.c
* Description: Compliant case for MISRA C:2025 Rule 17.3 (R017).
********************************************************************************
*/

/* R017 (17.3) compliant: every function called here has a declaration in scope first.

   The last three functions are the shapes that must stay silent. A compiler builtin is
   declared implicitly too, but writing one is not this rule's subject — the implementation
   provides it, and depending on it is Dir 1.2's question. The '__' prefix is what
   separates the two, and it is not cosmetic: 'va_start' arrives in the tree as
   __builtin_va_start and an atomic fence as __c11_atomic_thread_fence, while a *library*
   name used without its header is declared implicitly as a builtin as well and is a
   genuine breach. */

#include <stdarg.h> //@ R015
#include <stdint.h>
#include <string.h>

static int32_t helper(int32_t value);
static int32_t helper(int32_t value)
{
    return value + 1;
}

static int32_t call_a_declared_function(void);
static int32_t call_a_declared_function(void)
{
    return helper(1);
}

/* Declared by its own header, so nothing is invented. */
static uint32_t length_with_the_header(const char* text);
static uint32_t length_with_the_header(const char* text)
{
    return (uint32_t)strlen(text);
}

/* A builtin written out by name. */
/* R024 (17.11) rides along: a function that never returns should say so. */
static void stop_now(void);
static void stop_now(void)        //@ R024
{
    __builtin_trap();       //@ R202
}

/* va_start and va_end expand to builtins; R015 (17.1) is the rule that speaks about
   them, and it does. */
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

    return total;
}
