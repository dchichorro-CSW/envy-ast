/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_eof_cast_back.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.7 (R180).
********************************************************************************
*/

/* R180 (22.7) non-compliant: the value compared with EOF was converted to something narrower
   or different, and then cast back to int -- explicitly, in the code or in a macro the
   project wrote. The cast back does not restore what the first conversion lost, but its
   type is int, so until 2026-10-16 a test of the written type alone passed every one of
   these. It is looked through now, and the operand judged by what it converts.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call too. */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define AS_INT(x) ((int32_t)(x))

static int32_t narrowed_then_widened(void);
static int32_t narrowed_then_widened(void)
{
    const char c8 = (char)getchar();        //@ R153

    return ((int32_t)c8 == EOF) ? 1 : 0;    //@ R180
}

static int32_t converted_twice_in_one_place(void);
static int32_t converted_twice_in_one_place(void)
{
    return (EOF == (int32_t)(char)getchar()) ? 1 : 0; //@ R153 R180
}

static int32_t cast_back_twice(int16_t half);
static int32_t cast_back_twice(int16_t half)
{
    return ((int32_t)(int32_t)half != EOF) ? 1 : 0; //@ R180
}

static int32_t through_a_wider_type(void);
static int32_t through_a_wider_type(void)
{
    return ((int32_t)(int64_t)getchar() == EOF) ? 1 : 0; //@ R153 R180
}

static int32_t cast_back_by_a_macro(char byte);
static int32_t cast_back_by_a_macro(char byte)
{
    return (AS_INT(byte) == EOF) ? 1 : 0;   //@ R180
}

static int32_t a_truth_value_cast_back(bool seen);
static int32_t a_truth_value_cast_back(bool seen)
{
    return ((int32_t)seen == EOF) ? 1 : 0;  //@ R100 R180
}
