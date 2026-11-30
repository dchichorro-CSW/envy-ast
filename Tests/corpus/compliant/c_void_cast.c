/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_void_cast.c
* Description: Compliant case for MISRA C:2025 Rule 17.7 (R020).
********************************************************************************
*/

/* R020 compliant: the discarded result is explicitly cast to void. */
static int compute2(int x)                  //@ R207 R207
{
    return x * 2;
}
static int run2(int x);                     //@ R207 R207
static int run2(int x)                      //@ R207 R207
{
    (void)compute2(x);
    return x;
}
