/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_hash_then_paste.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.11 (R145).
********************************************************************************
*/

/* R145 non-compliant: a parameter that follows the stringizing operator is
   immediately followed by the token-pasting operator (Rule 20.11) — the order in
   which the two apply is unspecified. R144 also fires: the operators are used. */
#define TAGGED(first, second)  #first ## second   //@ R144 R145 R055

static int placeholder(int value);          //@ R207 R207
static int placeholder(int value)           //@ R207 R207
{
    return value;
}
