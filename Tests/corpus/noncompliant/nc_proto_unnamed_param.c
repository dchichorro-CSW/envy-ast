/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_proto_unnamed_param.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.2 (R034).
********************************************************************************
*/

/* R034 non-compliant: the parameter in this prototype has no name. */
static void configure(int);   //@ R034 R207
