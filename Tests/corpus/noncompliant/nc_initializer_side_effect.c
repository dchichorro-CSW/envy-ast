/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_initializer_side_effect.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.1 (R116).
********************************************************************************
*/

/* R116 non-compliant: an initializer list that contains a persistent side effect.
   The order in which the language evaluates the elements of a list is unspecified,
   so where two of them do something the result depends on a choice the compiler
   makes; one is enough to break the rule, which is what the standard's own first
   example shows.

   Two of the lines carry R118 as well, and correctly: a full expression holding an
   increment must hold no other side effect, and those two hold a second increment
   and a call respectively. The list with two increments carries R117 too: the
   elements of a list are unsequenced with respect to each other, so an object
   modified twice among them is Rule 13.2's defect as well as this one's. */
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
    /* A volatile object read straight into the list. */
    int sampled[2] = { g_status, 0 }; //@ R116 R207

    /* Two modifications, whose order relative to each other is not fixed. */
    int counted[2] = { g_count++, g_count++ }; //@ R116 R117 R118 R207

    /* A nested list: the element that has to move is inside an inner brace. */
    int table[2][2] = { { seed, 0 }, { g_status, 0 } }; //@ R116 R207

    /* A compound literal belongs to no declaration, and the rule reaches it just the
       same. */
    const int total = take((const int[2]){ g_count++, seed }); //@ R116 R118 R207

    return sampled[0] + counted[0] + table[1][0] + total;
}
