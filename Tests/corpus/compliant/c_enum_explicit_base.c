/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_enum_explicit_base.c
* Description: Compliant case for MISRA C:2025 Rule 8.12 (R033).
********************************************************************************
*/

/* R033 compliant: an explicit base followed by implicit values that stay distinct. */
enum
{
    BASE = 10,
    NEXT,
    LAST
};
