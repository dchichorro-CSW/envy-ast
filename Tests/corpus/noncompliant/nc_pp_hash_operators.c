/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_hash_operators.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.10 (R144).
********************************************************************************
*/

/* R144 non-compliant: uses the stringizing and token-pasting operators, which
   Rule 20.10 advises against. Each definition is reported once, at its name. */
#define STRINGIZE(value)       #value           //@ R144 R055
#define CONCAT(left, right)    left ## right    //@ R144 R055
#define FIELD_NAME(suffix)     field_ ## suffix //@ R144 R055

static int placeholder(int value);          //@ R207 R207
static int placeholder(int value)           //@ R207 R207
{
    return value;
}
