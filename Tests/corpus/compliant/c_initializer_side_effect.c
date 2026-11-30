/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_initializer_side_effect.c
* Description: Compliant case for MISRA C:2025 Rule 13.1 (R116).
********************************************************************************
*/

/* R116 compliant: every initializer list is built from values that are already
   settled. Whatever has an effect happens in a statement of its own, before the
   declaration, so the order in which the language evaluates the elements cannot
   matter. */
static volatile int g_status;               //@ R207
static int          g_count;                //@ R207

static int take(const int values[2]);       //@ R207
static int take(const int values[2])        //@ R207
{
    return values[0] + values[1];
}

static int build(int seed);                 //@ R207 R207
static int build(int seed)                  //@ R207 R207
{
    int sampled = 0;                        //@ R207
    int first   = 0;                        //@ R207
    int second  = 0;                        //@ R207

    /* The volatile object is read once, here, and the lists then read a plain local. */
    sampled = g_status;

    /* The same for the two counter values: settled before any list is written. */
    g_count = g_count + 1;
    first   = g_count;
    g_count = g_count + 1;
    second  = g_count;

    const int values[2]   = { sampled, 0 }; //@ R207
    const int counted[2]  = { first, second }; //@ R207
    const int table[2][2] = { { seed, 0 }, { sampled, 0 } }; //@ R207
    const int total       = take((const int[2]){ first, seed }); //@ R207

    return values[0] + counted[0] + table[1][0] + total;
}
