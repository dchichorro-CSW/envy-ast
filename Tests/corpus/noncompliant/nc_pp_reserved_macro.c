/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_reserved_macro.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.15 (R149).
********************************************************************************
*/

/* R149 non-compliant: defines and undefines names the Standard reserves — an
   identifier beginning with an underscore belongs to the implementation, and
   Rule 20.15 also forbids touching the operator that tests for a definition. */
#define _INTERNAL_STATE  1      //@ R149
#define __VENDOR_HOOK(x) (x)    //@ R149

#undef _INTERNAL_STATE          //@ R139 R149

static int use_state(int value);            //@ R207 R207
static int use_state(int value)             //@ R207 R207
{
    return __VENDOR_HOOK(value);
}
