/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_enum_middle.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.12 (R033).
********************************************************************************
*/

/* R033 non-compliant: Q's implicit value 3 collides with the explicit R_VAL = 3. */
enum
{
    P = 2,
    Q,            //@ R033
    R_VAL = 3
};
