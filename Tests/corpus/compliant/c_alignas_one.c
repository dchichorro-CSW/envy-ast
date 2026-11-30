/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_alignas_one.c
* Description: Compliant case for MISRA C:2025 Rules 8.16 and 8.17 (R037, R038).
********************************************************************************
*/

/* R037/R038 compliant: a single explicit, non-zero alignment specifier, and an
   object with no alignment specifier at all. */
static _Alignas(16) int aligned_slot;       //@ R207
static int plain_slot;                      //@ R207
