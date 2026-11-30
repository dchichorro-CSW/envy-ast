/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_enum_explicit_dup.c
* Description: Compliant case for MISRA C:2025 Rule 8.12 (R033).
********************************************************************************
*/

/* R033 compliant: two explicit constants share a value. Rule 8.12 governs only
   implicitly-valued constants, so a deliberate explicit duplicate is out of scope
   and must not be flagged. */
enum
{
    ON = 1,
    ENABLED = 1
};
