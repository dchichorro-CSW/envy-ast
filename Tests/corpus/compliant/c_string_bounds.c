/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_string_bounds.c
* Description: Compliant case for MISRA C:2025 Rules 21.18 and 21.17 (R165, R164).
********************************************************************************
*/

/* R165/R164 compliant: every constant length fits the object, and every literal fits the
   array it is copied into, counting the terminator. A length the compiler cannot
   evaluate, or a pointer whose object cannot be told, is left alone — that is the
   undecidable half of both rules. */

#include <string.h>

static void copy_exactly_the_size(const char* source);
static void copy_exactly_the_size(const char* source)
{
    char buffer[8];

    (void)memcpy(buffer, source, 8U);
}

static void copy_fewer_than_the_size(const char* source);
static void copy_fewer_than_the_size(const char* source)
{
    char buffer[8];

    (void)memcpy(buffer, source, 4U);
}

static void copy_a_computed_length(const char* source, unsigned long n); //@ R207
static void copy_a_computed_length(const char* source, unsigned long n) //@ R207
{
    char buffer[8];

    /* Not a constant: nothing is claimed about how much this moves. */
    (void)memcpy(buffer, source, n);
}

static void copy_a_literal_that_fits(void);
static void copy_a_literal_that_fits(void)
{
    char buffer[8];

    /* Five characters and a terminator: six bytes into eight. */
    (void)strcpy(buffer, "hello");
}

static void through_a_pointer(char* destination, const char* source);
static void through_a_pointer(char* destination, const char* source)
{
    /* Where the destination points cannot be told here, so there is no size to check. */
    (void)memcpy(destination, source, 32U);
}
