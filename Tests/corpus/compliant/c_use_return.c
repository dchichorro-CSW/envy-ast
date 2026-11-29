/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_use_return.c
* Description: Compliant case for MISRA C:2025 Rule 17.7 (R020).
********************************************************************************
*/

/* R020 compliant: the non-void result is used. */
static int compute3(int x)                  //@ R207 R207
{
    return x * 2;
}
static int run3(int x);                     //@ R207 R207
static int run3(int x)                      //@ R207 R207
{
    int r = compute3(x);                    //@ R207
    return r;
}
