/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_proto_empty.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.2 (R034).
********************************************************************************
*/

/* R034 non-compliant: an empty parameter list is not prototype form; a function
   that takes no parameters must be declared with 'void'. */
static int reset_state();   //@ R034 R207
