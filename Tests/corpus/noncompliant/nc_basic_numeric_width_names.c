/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_basic_numeric_width_names.c
* Description: Non-compliant case for MISRA C:2025 Dir 4.6 (R207).
********************************************************************************
*/

/* R207 (Dir 4.6) non-compliant: typedefs of basic types whose names contain the letters
   of 'byte' or 'word' without stating a width -- a password, a keyword, a count of bytes
   left, a pointer to a word. Until the review of 2026-10-17 any name containing those
   letters was passed over as a width named by convention, and then a whole part of the
   name; since the user's decision of the same day neither is, and a name that names a
   width only by convention is reported too (nc_basic_numeric_convention_names.c). */
#include <stdint.h>

typedef int            password_t;       //@ R207
typedef unsigned int   keyword_id;       //@ R207
typedef unsigned int   bytes_left_t;     //@ R207
typedef unsigned short WORDPTR;          //@ R207

static password_t   s_password;
static keyword_id   s_keyword;
static bytes_left_t s_left;
static WORDPTR      s_pointer;

static int32_t total(void);
static int32_t total(void)
{
    return (int32_t)s_password + (int32_t)s_keyword + (int32_t)s_left + (int32_t)s_pointer;
}
