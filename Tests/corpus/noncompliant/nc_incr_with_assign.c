/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_incr_with_assign.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.3 (R118).
********************************************************************************
*/

/* R118 non-compliant: an increment or decrement combined with an assignment in
   one full expression. Which of the two updates happens first is not fixed, and
   the increment is easy to miss where a reader is looking for a value. */
static int shuffle(int seed);               //@ R207 R207
static int shuffle(int seed)                //@ R207 R207
{
    int a = seed;                           //@ R207
    int b = seed;                           //@ R207
    int c = seed;                           //@ R207
    int t;                                  //@ R207

    t = b++;        //@ R118
    a = ++b + c;    //@ R118
    a += c--;       //@ R118

    return t + a + b + c;
}
