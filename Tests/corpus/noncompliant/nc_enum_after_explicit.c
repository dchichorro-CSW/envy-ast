/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_enum_after_explicit.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.12 (R033).
********************************************************************************
*/

/* R033 non-compliant: B's implicit value 1 collides with the explicit C = 1. */
enum
{
    A,
    B,            //@ R033
    C = 1
};
