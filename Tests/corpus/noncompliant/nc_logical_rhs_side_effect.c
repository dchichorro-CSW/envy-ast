/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_logical_rhs_side_effect.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.5 (R120).
********************************************************************************
*/

/* R120 non-compliant: the right-hand operand of && or || carries a persistent side
   effect. That operand is evaluated only when the left one has not already settled
   the answer, so a modification written there happens on some paths and not on
   others — while a reader sees only a condition.

   Two of the lines carry R119 as well, and necessarily so: an assignment written in
   a condition always has its value used, which is Rule 13.4's defect. The increment
   and the volatile read do not, which is why those lines report R120 alone. */
static volatile int g_status;               //@ R207
static int          g_count;                //@ R207

static int decide(int flag, int limit);     //@ R207 R207 R207
static int decide(int flag, int limit)      //@ R207 R207 R207
{
    int taken = 0;                          //@ R207
    int local = 0;                          //@ R207

    /* An assignment: 'local' is set only when flag is non-zero. */
    if ((flag != 0) && ((local = limit) > 0)) //@ R120 R119
    {
        taken = 1;
    }

    /* An increment, this time behind an || that short-circuits the other way. */
    if ((flag == 0) || (g_count++ > limit)) //@ R120
    {
        taken = 2;
    }

    /* A volatile read is an access, and the standard counts an access to a volatile
       object as a persistent side effect in its own right. */
    if ((flag != 0) && (g_status != 0)) //@ R120
    {
        taken = 3;
    }

    /* Nested: the inner && answers for its own right operand, so the modification is
       reported once, at the operator that guards it. */
    if ((flag != 0) && ((limit > 0) && ((local = limit) != 0))) //@ R120 R119
    {
        taken = 4;
    }

    return taken + local;
}
