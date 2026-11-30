/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_goto_comment.c
* Description: Compliant case for MISRA C:2025 Rule 15.1 (R002).
********************************************************************************
*/

/*
 * R002 compliant, false-positive guard: the word goto appears only inside
 * comments, never as a statement. An AST-based check must not flag it.
 */
static int clamp_low(int x);                //@ R207 R207
static int clamp_low(int x)                 //@ R207 R207
{
    int r = x;                              //@ R207
    /* we could goto a label here, but we deliberately do not */
    if (x < 0)
    {
        r = 0;
    }
    return r;
}
