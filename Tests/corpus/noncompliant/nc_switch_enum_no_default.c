/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_enum_no_default.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.4 (R011).
********************************************************************************
*/

/* R011 non-compliant: switch over a value with no default handling. */
static int to_code(int state);              //@ R207 R207
static int to_code(int state)               //@ R207 R207
{
    int code = 0;                           //@ R207
    switch (state) //@ R011
    {
        case 0:  code = 100; break;
        case 1:  code = 200; break;
    }
    return code;
}
