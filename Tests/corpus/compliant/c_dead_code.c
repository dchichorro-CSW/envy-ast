/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_dead_code.c
* Description: Compliant case for MISRA C:2025 Rule 2.2 (R052).
********************************************************************************
*/

/* R052 compliant: every statement either does something, or says in the code that
   its value is deliberately unused. */
static int          g_total;                //@ R207
static volatile int g_register;             //@ R207

static int side_effect(int value);          //@ R207 R207
static int side_effect(int value)           //@ R207 R207
{
    g_total = g_total + value;

    return g_total;
}

static int accumulate(int step, int limit); //@ R207 R207 R207
static int accumulate(int step, int limit)  //@ R207 R207 R207
{
    int total = 0;                          //@ R207

    /* Operations that do something. */
    total = total + step;
    total += step;
    total++;

    /* A call has an effect this rule cannot judge; its unused return value is Rule
       17.7's question, and the cast to void is the answer to that one — which is also
       this rule's own first exception. */
    (void)side_effect(step);

    /* Reading a volatile object is an access the hardware observes, so the statement
       does something even though it computes nothing — the register-read-to-clear
       idiom depends on exactly that. */
    g_register;

    /* An initialisation is a declaration rather than an expression statement, so the
       rule's third note keeps it out of scope whatever it computes. */
    {
        const int unused_sum = total + limit; //@ R207

        total = total + unused_sum;
    }

    return total;
}
