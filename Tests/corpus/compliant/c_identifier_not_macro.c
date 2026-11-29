/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_identifier_not_macro.c
* Description: Compliant case for MISRA C:2025 Rule 5.5 (R067).
********************************************************************************
*/

/* R067 compliant: macros used the way macros are meant to be used, with no identifier
   anywhere in the unit sharing a name with one.

   Two things a looser reading would report and this fixture locks out. A macro's
   *parameter* names are not macro names — 'value' and 'factor' below are free for
   ordinary identifiers to use, and the function's parameter does exactly that. And a
   macro that is invoked leaves no identifier of its own name behind: SCALE appears
   several times below and survives preprocessing nowhere. */

#define SCALE(value, factor)   ((value) * (factor))
#define OFFSET(value, amount)  ((value) + (amount))
#define BUFFER_LIMIT           128

static int adjusted(int value);             //@ R207 R207
static int adjusted(int value)              //@ R207 R207
{
    int factor = 2;                         //@ R207
    int amount = BUFFER_LIMIT;              //@ R207

    return OFFSET(SCALE(value, factor), amount);
}
