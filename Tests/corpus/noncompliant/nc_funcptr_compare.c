/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_funcptr_compare.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.12 (R025).
********************************************************************************
*/

/* R025 non-compliant: two bare function names compared as pointer values. */
static void left(void);
static void left(void) {}
static void right(void);
static void right(void) {}
static int same(void);                      //@ R207
static int same(void)                       //@ R207
{
    int r = (left == right);  //@ R025 //@ R025 R098 R207
    return r;
}
