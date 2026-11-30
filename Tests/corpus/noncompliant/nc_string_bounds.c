/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_string_bounds.c
* Description: Non-compliant case for MISRA C:2025 Rules 21.18 and 21.17 (R165, R164).
********************************************************************************
*/

/* R165 (21.18) and R164 (21.17): a length or a literal that does not fit the object the
   call is given. Both the bound and the size are written down in every case here, which
   is what makes them decidable at all.

   Rule 21.15/21.16 constrain the same calls' pointer types, and Rule 21.17's own list
   overlaps 21.14's, so other findings ride along on some lines. */

#include <string.h>

static void copy_too_many_bytes(const char* source);
static void copy_too_many_bytes(const char* source)
{
    char small[4];

    /* Eight bytes into four. */
    (void)memcpy(small, source, 8U);            //@ R165
}

static void set_too_many_bytes(void);
static void set_too_many_bytes(void)
{
    char small[4];

    (void)memset(small, 0, 16U);                //@ R165
}

static void copy_a_literal_that_does_not_fit(void);
static void copy_a_literal_that_does_not_fit(void)
{
    char small[4];

    /* "hello" is five characters and a terminator: six bytes into four. */
    (void)strcpy(small, "hello");               //@ R164
}
