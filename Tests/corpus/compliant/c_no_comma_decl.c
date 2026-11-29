/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_no_comma_decl.c
* Description: Compliant case for MISRA C:2025 Rule 12.3 (R045).
********************************************************************************
*/

/* R045 compliant: commas that separate declarators are not the comma operator. */
static int sum_two(void);                   //@ R207
static int sum_two(void)                    //@ R207
{
    int a = 1, b = 2;                       //@ R207 R207
    return a + b;
}
