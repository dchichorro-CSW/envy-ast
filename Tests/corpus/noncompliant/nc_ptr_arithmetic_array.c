/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ptr_arithmetic_array.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.4 (R125).
********************************************************************************
*/

/* R125 non-compliant: an array name decays to a pointer at the operator, so
   arithmetic on it is arithmetic on a pointer. The subscript form beside each one
   is the rewrite the rule asks for. */
static void fill(int n);                    //@ R207
static void fill(int n)                     //@ R207
{
    unsigned char  a[10];                   //@ R207
    unsigned char *p;                       //@ R207

    p = a + 3;                //@ R125
    *(a + 1) = 0U;            //@ R125
    *(a + n) = *(a + n - 1);  //@ R125 R125 R125

    a[2] = 0U;
    p[0] = 0U;
}
