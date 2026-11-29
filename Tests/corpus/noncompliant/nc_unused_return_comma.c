/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unused_return_comma.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.7 (R020).
********************************************************************************
*/

/* R020 non-compliant: a non-void return value discarded as a comma's left operand. */
static int step(int x);                     //@ R207 R207
static int run(int x);                      //@ R207 R207
static int run(int x)                       //@ R207 R207
{
    int y = (step(x), x);   //@ R020 R045 R207
    return y;
}
