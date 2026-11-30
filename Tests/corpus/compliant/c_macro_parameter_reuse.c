/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_macro_parameter_reuse.c
* Description: Compliant case for MISRA C:2025 Rule 5.4 (R066).
********************************************************************************
*/

/* R066 compliant: one macro's parameter names may repeat another's, and a looser
   reading of the rule would report this.

   A parameter is live only while its own macro is expanding, so 'value' in SCALE and
   'value' in OFFSET can never stand for one another — the rule permits this outright,
   and only the *name* of a macro being defined is compared against the parameters of
   the macros already in force. */

#define SCALE(value, factor)   ((value) * (factor))
#define OFFSET(value, amount)  ((value) + (amount))
#define BLEND(value, factor)   OFFSET(SCALE((value), (factor)), 1)

static int adjusted(int value);             //@ R207 R207
static int adjusted(int value)              //@ R207 R207
{
    return BLEND(value, 2);
}
