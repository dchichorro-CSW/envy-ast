/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_alignas_type.c
* Description: Compliant case for MISRA C:2025 Rules 8.16 and 8.17 (R037, R038).
********************************************************************************
*/

/* R037/R038 compliant: a single alignment specifier given as a type — it is not a
   zero integer constant, and there is only one. */
static _Alignas(double) int measurement;    //@ R207
