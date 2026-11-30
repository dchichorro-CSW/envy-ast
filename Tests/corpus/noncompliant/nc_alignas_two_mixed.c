/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_alignas_two_mixed.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.17 (R038).
********************************************************************************
*/

/* R038 non-compliant: two alignment specifiers — one an expression, one a type. */
static _Alignas(16) _Alignas(double) int gauge;   //@ R038 R207
