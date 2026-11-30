/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_alignas_two.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.17 (R038).
********************************************************************************
*/

/* R038 non-compliant: two explicit alignment specifiers on one object. */
static _Alignas(16) _Alignas(8) int buffer_head;   //@ R038 R207
