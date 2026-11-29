/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_alignas_separate.c
* Description: Compliant case for MISRA C:2025 Rule 8.17 (R038).
********************************************************************************
*/

/* R038 compliant: two objects, each with a single alignment specifier — the count
   is per object, not per file. */
static _Alignas(16) int first_slot;         //@ R207
static _Alignas(8) int second_slot;         //@ R207
