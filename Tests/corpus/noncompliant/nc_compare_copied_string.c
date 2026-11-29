/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_compare_copied_string.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.14 (R161).
********************************************************************************
*/

/* R161 (21.14) non-compliant: a character array the same block has just copied a string into
   -- with strcpy, strcat or sprintf -- compared with memcmp. The array holds a null-terminated
   string at that point, and the comparison runs on past the terminator into whatever the
   array held before. Until 2026-10-16 only a literal, or an array a literal initialises, was
   taken for a string.

   R163 (21.16) rides along on every comparison: a character array is not on its list. Rule
   21.6 bans sprintf, so R153 rides on that call. */

#include <stdint.h>
#include <stdio.h>
#include <string.h>

static char g_name[16];
static char g_other[16];

static int32_t copied_then_compared(void);
static int32_t copied_then_compared(void)
{
    (void)strcpy(g_name, "probe");
    (void)strcpy(g_other, "probe");

    return memcmp(g_name, g_other, sizeof(g_name)); //@ R161 R163
}

static int32_t appended_then_compared(const char* tail);
static int32_t appended_then_compared(const char* tail)
{
    (void)strcat(g_name, tail);

    return (memcmp(g_other, g_name, 8U) == 0) ? 1 : 0; //@ R161 R163
}

static int32_t printed_then_compared(int32_t value);
static int32_t printed_then_compared(int32_t value)
{
    char local[16];

    (void)sprintf(local, "%d", value);          //@ R153

    if (memcmp(local, g_other, sizeof(local)) != 0) //@ R161 R163
    {
        return 1;
    }

    return 0;
}
