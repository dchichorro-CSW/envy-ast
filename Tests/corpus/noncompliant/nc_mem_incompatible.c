/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_mem_incompatible.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.15 (R162).
********************************************************************************
*/

/* R162 non-compliant: the two pointer arguments of a byte copy, move or compare
   address different types. The operation then runs over objects with different
   representations, which usually means the wrong object or the wrong size is in
   play — MISRA's own example is copying 8 bytes of a uint16_t array into a
   uint8_t one. */
#include <string.h>

static void copy_widths(unsigned char *s1, unsigned short *s2); //@ R207 R207
static void copy_widths(unsigned char *s1, unsigned short *s2)   //@ R086 R207 R207
{
    (void)memcpy(s1, s2, 8U);    //@ R162
    (void)memmove(s1, s2, 8U);   //@ R162
}

static int differs(const signed char *a, const unsigned char *b); //@ R207 R207 R207
static int differs(const signed char *a, const unsigned char *b) //@ R207 R207 R207
{
    /* signed char and unsigned char are distinct types, so this is 21.15 as well. */
    return memcmp(a, b, 4U);   //@ R162
}
