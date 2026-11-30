/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_proto_empty_def.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.2 (R034).
********************************************************************************
*/

/* R034 non-compliant: a function defined with an empty parameter list is not in
   prototype form; a function that takes no parameters must use '(void)'. */
static int fresh_id();   //@ R034 R207
static int fresh_id()   //@ R034 R207
{
    return 0;
}
