/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_enum_implicit_first.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.12 (R033).
********************************************************************************
*/

/* R033 non-compliant: RED's implicit value 0 collides with the explicit GREEN = 0. */
enum Color
{
    RED,          //@ R033
    GREEN = 0,
    BLUE
};
