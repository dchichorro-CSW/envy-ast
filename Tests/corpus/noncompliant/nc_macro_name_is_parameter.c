/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_macro_name_is_parameter.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.4 (R066).
********************************************************************************
*/

/* R066 non-compliant: a macro whose name is one already in use as a parameter of a
   macro that is still defined. The rule names this case explicitly, and unlike the
   long-identifier form it needs no significant-character limit to bite — the names
   are simply the same. Reading the replacement list of CLAMP no longer tells you
   what 'high' stands for, because that depends on where the reader is looking. */

#define CLAMP(value, low, high)   (((value) < (low)) ? (low) : (((value) > (high)) ? (high) : (value)))
#define SCALE_BY(factor, offset)  (((factor) * 2) + (offset))   //@ R055

#define high    100         //@ R066
#define offset  7           //@ R066

static int limited(int value);              //@ R207 R207
static int limited(int value)               //@ R207 R207
{
    return CLAMP(value, 0, high) + offset;
}
