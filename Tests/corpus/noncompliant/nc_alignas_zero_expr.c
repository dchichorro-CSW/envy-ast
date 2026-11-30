/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_alignas_zero_expr.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.16 (R037).
********************************************************************************
*/

/* R037 non-compliant: the alignment expression evaluates to zero. */
static _Alignas(4 - 4) int slot;   //@ R037 R207
