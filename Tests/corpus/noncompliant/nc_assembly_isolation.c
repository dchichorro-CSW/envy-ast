/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_assembly_isolation.c
* Description: Non-compliant case for MISRA C:2025 Dir 4.3 (R204).
********************************************************************************
*/

/* R204 (Dir 4.3) — assembly that is not confined to a place set aside for it.

   "A place set aside" is a judgement, which is why this is a directive rather than a rule.
   What a syntax tree settles is the negative — constructs that prove the function around
   the assembly is *not* a wrapper for it:

     - the body calls into the program as well, so it is doing two jobs;
     - the assembly sits inside a branch, a loop or a nested block, so control reaches it
       conditionally rather than the function existing to execute it.

   Everything else stays silent, and c_assembly_isolation.c holds those shapes. */

#include <stdint.h>

extern void configure_peripheral(void);     //@ R088

/* Assembly mixed into a routine that also drives the program — the shape real bootloader
   code takes, and the one the directive is aimed at. */
static void enter_critical_section(void);
static void enter_critical_section(void)
{
    __asm volatile("cpsid i" ::: "memory");  //@ R204

    configure_peripheral();

    __asm volatile("cpsie i" ::: "memory");  //@ R204
}

/* Reached only on one path, so the function does not exist to execute it. */
static void barrier_when_asked(int32_t needed);
static void barrier_when_asked(int32_t needed)
{
    if (needed != 0)
    {
        __asm volatile("dsb" ::: "memory");  //@ R204
    }
}

/* Inside a loop, for the same reason. */
static void spin(uint32_t count);
static void spin(uint32_t count)
{
    uint32_t index = 0U;

    for (index = 0U; index < count; index++)
    {
        __asm volatile("nop");               //@ R204
    }
}
