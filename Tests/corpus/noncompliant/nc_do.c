/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_do.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.6 (R001).
********************************************************************************
*/

/* R001 non-compliant: the body of a 'do' loop must be a brace-enclosed block.
   The body also carries an assignment and a decrement in one expression (R118). */
static int countdown(int n);                //@ R207 R207
static int countdown(int n)                 //@ R207 R207
{
    int s = 0;                              //@ R207
    do s = s + n--; while (n > 0); //@ R001 R021 R118
    return s;
}
