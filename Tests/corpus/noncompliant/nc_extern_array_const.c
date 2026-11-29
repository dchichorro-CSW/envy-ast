/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_extern_array_const.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.11 (R035).
********************************************************************************
*/

/* R035 non-compliant: an external const array declared without a size. */
extern const char banner[];   //@ R035 R088
