/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_extern_array_2d.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.11 (R035).
********************************************************************************
*/

/* R035 non-compliant: the outer dimension of an external array is unspecified. */
extern int grid[][8];   //@ R035 R088 R207
