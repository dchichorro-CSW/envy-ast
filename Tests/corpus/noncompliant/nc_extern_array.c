/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_extern_array.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.11 (R035).
********************************************************************************
*/

/* R035 non-compliant: an array with external linkage declared without a size. */
extern int lookup[];   //@ R035 R088 R207

static int first(void);                     //@ R207
static int first(void)                      //@ R207
{
    return lookup[0];
}
