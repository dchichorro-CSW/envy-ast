/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_assembly_isolation.c
* Description: Compliant case for MISRA C:2025 Dir 4.3 (R204).
********************************************************************************
*/

/* R204 (Dir 4.3) compliant: every assembly instruction is what its function exists to
   execute, or is written inside a macro.

   These are the shapes the rule must stay silent on, and they are what real firmware is
   full of — a small named routine whose whole job is one barrier or one mask instruction.
   Reporting them would make the directive unusable on the code it matters most for. */

#include <stdint.h>

/* A macro is one of the three places the directive names outright. */
#define MEMORY_BARRIER() __asm volatile("dsb" ::: "memory")

static void data_barrier(void);
static void data_barrier(void)
{
    __asm volatile("dsb" ::: "memory");
}

static void instruction_barrier(void);
static void instruction_barrier(void)
{
    __asm volatile("isb" ::: "memory");
}

/* Several instructions, but the function still does nothing else. */
static void full_barrier(void);
static void full_barrier(void)
{
    __asm volatile("dsb" ::: "memory");
    __asm volatile("isb" ::: "memory");
}

/* Reading a value out is still encapsulation: the declaration and the return are the
   wrapper, not a second job. */
static uint32_t read_priority_mask(void);
static uint32_t read_priority_mask(void)
{
    uint32_t mask = 0U;

    __asm volatile("mrs %0, primask" : "=r"(mask));

    return mask;
}

/* Written inside a macro, so the assembly has a name of its own. */
static void through_a_macro(void);
static void through_a_macro(void)
{
    MEMORY_BARRIER();
}
