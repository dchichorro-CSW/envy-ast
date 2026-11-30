/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_enum_sequential.c
* Description: Compliant case for MISRA C:2025 Rule 8.12 (R033).
********************************************************************************
*/

/* R033 compliant: every value is implicit and sequential, so all are distinct. */
enum
{
    MON,
    TUE,
    WED,
    THU
};
