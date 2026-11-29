/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_init_partial_subobjects.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.3 (R091).
********************************************************************************
*/

/* R091 (9.3) non-compliant: an array SUB-OBJECT partly initialised -- a row of a
   matrix, an array member of a structure, a row a left-out brace filled -- and the
   exception 1 forms that are not '{ 0 }': '{ 0U }' and '{ '\0' }' are other values that
   happen to be zero, and the rule makes both non-compliant. A string is
   the exception for an array of CHARACTERS only, so a string giving the first of three
   pointers, or the first row of a matrix of characters, leaves the rest to the language. */
#include <stdint.h>

struct members
{
    int32_t values[3];
    int32_t count;
};

static int32_t        g_rows[2][3]    = { { 1, 2, 3 }, { 4 } };            //@ R091
static struct members g_member        = { { 1 }, 2 };                      //@ R091
static uint8_t        g_suffixed[4]   = { 0U };                            //@ R091
static char           g_character[4]  = { '\0' };                          //@ R091
static const char*    g_names[3]      = { "x" };                           //@ R091
static char           g_lines[2][4]   = { "ab" };                          //@ R091
static int32_t        g_elided[2][2]  = { 1, 2, 3 };                       //@ R090 R091

static int32_t use(void);
static int32_t use(void)
{
    return g_rows[0][0] + g_member.count + ( int32_t ) g_suffixed[0] + ( int32_t ) g_character[0] +
           ( ( g_names[0] == g_names[1] ) ? 1 : 0 ) + ( int32_t ) g_lines[0][0] + g_elided[0][0];
}
