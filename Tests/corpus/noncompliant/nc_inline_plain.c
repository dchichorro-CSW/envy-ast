/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_inline_plain.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.10 (R032).
********************************************************************************
*/

/* R032 non-compliant: an inline function with external linkage (no static). */
inline int square(int x);   //@ R032 R088 R207 R207
inline int square(int x)   //@ R032 R207 R207
{
    return x * x;
}
