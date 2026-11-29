/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_basic_numeric_typedef.c
* Description: Compliant case for MISRA C:2025 Dir 4.6 (R207).
********************************************************************************
*/

/* R207 (Dir 4.6) compliant: typedefs a basic type may appear in, and those it does not
   appear in at all. A name that states the width it fixes is the vehicle the directive
   asks for; an abstract type defined through one of those needs no width of its own;
   plain char is the type for text; and the project's Boolean, which the analyser has
   been told about, is not a number. A pointer type built from a basic type is not asked
   about here -- raw_pointer_t is named so that nothing else excuses it. A name that
   states a width by convention rather than in figures -- a byte, a word -- is reported
   since 2026-10-17, the user's decision, and the two this file held are in
   nc_basic_numeric_signed_words.c. */
#include <stddef.h>
#include <stdint.h>

//@boolean-type flag_t

typedef signed short   s16_t;
typedef unsigned int   word32_t;
typedef int16_t        torque_t;
typedef char           text_char_t;
typedef unsigned char  flag_t;
typedef unsigned char *raw_pointer_t;

static s16_t          s_small;
static word32_t       s_word;
static torque_t       s_torque;
static text_char_t    s_letter;
static flag_t         s_flag;
static raw_pointer_t  s_bytes;

static int32_t total(void);
static int32_t total(void)
{
    return (int32_t)s_small + (int32_t)s_word + (int32_t)s_torque +
           ((s_bytes == NULL) ? 1 : 0) + ((s_letter == 'a') ? 1 : 0) + (s_flag ? 1 : 0);
}
