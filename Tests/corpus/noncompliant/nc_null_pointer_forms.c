/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_null_pointer_forms.c
* Description: Non-compliant case for MISRA C:2025 Rule 11.9 (R111).
********************************************************************************
*/

/* R111 (11.9) non-compliant: a zero-valued integer constant expression where a null
   pointer is meant, written as something other than NULL. The amplification is stated
   of every such expression, not of the digit alone, so '( 5 - 5 )', a character
   constant, an enumerator and a cast integer all count. The
   '{ 0 }' exception is for an AGGREGATE: braces around a scalar's zero are not it, nor
   is '{ 0U }', nor a zero among other values in a larger list. */
#include <stdint.h>

enum zero_value
{
    ZERO_VALUE = 0
};

struct tagged
{
    int32_t  count;
    int32_t* pointer;
};

static int32_t*      g_difference = ( 5 - 5 );            //@ R111
static int32_t*      g_character  = '\0';                 //@ R111
static int32_t*      g_enumerator = ZERO_VALUE;           //@ R111
static int32_t*      g_narrowed   = ( uint8_t ) 0;        //@ R111
static int32_t*      g_scalar     = { 0 };                //@ R111
static struct tagged g_tail       = { 1, 0 };             //@ R111
static int32_t*      g_suffixed[2] = { 0U };              //@ R111 R091

static int32_t compare_forms(const int32_t* p);
static int32_t compare_forms(const int32_t* p)
{
    int32_t found = 0;

    if (p == ( 1 - 1 ))                                   //@ R111
    {
        found = 1;
    }

    return found + g_tail.count + ((g_difference == g_character) ? 1 : 0) +
           ((g_enumerator == g_narrowed) ? 1 : 0) + ((g_scalar == g_suffixed[0]) ? 1 : 0);
}
