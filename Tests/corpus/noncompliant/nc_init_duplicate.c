/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_init_duplicate.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.4 (R092).
********************************************************************************
*/

/* R092 non-compliant: an element given a value more than once in the same
   initializer. Only the last assignment survives, so a value the code plainly
   states is silently discarded.

   The mixed case is the one designated initializers make easy to miss: a
   designator also moves the position the next positional value takes, so '{ [1] =
   5, 7 }' fills element 1 and then element 2 — but '{ [2] = 5, 7 }' would have the
   7 land back on element 3. Here the positional value lands on an element an
   earlier designator already filled. */
struct Sample
{
    int first;                              //@ R207
    int second;                             //@ R207
};

static int g_twice[4] = { [1] = 5, [1] = 6 };            //@ R092 R207
static int g_mixed[4] = { [2] = 5, [0] = 1, 2, 3 };      //@ R092 R091 R207
static struct Sample g_member = { .second = 1, .second = 2 };   //@ R092
static struct Sample g_overwritten = { 1, .first = 9 };  //@ R092

static int total(void);                     //@ R207
static int total(void)                      //@ R207
{
    return g_twice[1] + g_mixed[0] + g_member.second + g_overwritten.first;
}
