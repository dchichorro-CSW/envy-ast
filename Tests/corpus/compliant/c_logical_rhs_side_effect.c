/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_logical_rhs_side_effect.c
* Description: Compliant case for MISRA C:2025 Rule 13.5 (R120).
********************************************************************************
*/

/* R120 compliant: the right-hand operand of every && and || only reads, so it does
   not matter whether the operator evaluates it. Anything with an effect is done in
   a statement of its own, before the condition. */
static volatile int g_status;               //@ R207
static int          g_count;                //@ R207

static int decide(int flag, int limit);     //@ R207 R207 R207
static int decide(int flag, int limit)      //@ R207 R207 R207
{
    int taken  = 0;                         //@ R207
    int local  = 0;                         //@ R207
    int status = 0;                         //@ R207

    /* Plain reads on both sides. */
    if ((flag != 0) && (limit > 0))
    {
        taken = 1;
    }

    /* The modification happens first, unconditionally, and the condition then reads
       what it produced. */
    local = limit;
    if ((flag != 0) && (local > 0))
    {
        taken = 2;
    }

    /* Same for the volatile access: read the register once into a local, then test
       the local. */
    status = g_status;
    if ((flag == 0) || (status != 0))
    {
        taken = 3;
    }

    /* A side effect in the *left* operand is not what this rule is about: the left
       operand of && and || is always evaluated. */
    g_count = limit;
    if ((g_count > 0) && (flag != 0))
    {
        taken = 4;
    }

    return taken + local + g_count;
}
