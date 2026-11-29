/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ptr_arithmetic.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.4 (R125).
********************************************************************************
*/

/* R125 non-compliant: +, -, += and -= applied to a pointer. Subscript syntax says
   which object is addressed and by how much; an advanced pointer does not. */
static void walk(unsigned char *p, int n);  //@ R207 R207
static void walk(unsigned char *p, int n)   //@ R207 R207
{
    unsigned char *q;                       //@ R207

    q = p + 5;       //@ R125
    q = p - 1;       //@ R125
    q += n;          //@ R125
    q -= n;          //@ R125

    *(p + 2) = 0U;   //@ R125

    /* The offset may be written on either side of '+'. */
    q = n + p;       //@ R125

    *q = 0U;
}
