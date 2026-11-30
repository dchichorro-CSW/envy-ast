/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_alignas_zero.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.16 (R037).
********************************************************************************
*/

/* R037 non-compliant: an alignment specification of zero has no effect. */
static _Alignas(0) int marker;   //@ R037 R207
