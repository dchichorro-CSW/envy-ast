/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_alignas_zero_and_two.c
* Description: Non-compliant C case: alignas zero and two.
********************************************************************************
*/

/* Non-compliant on two counts: two alignment specifiers (R038), one of which is
   an alignment of zero (R037). */
static _Alignas(16) _Alignas(0) int cell;   //@ R037 R038 R207
