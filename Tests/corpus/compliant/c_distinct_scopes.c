/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_distinct_scopes.c
* Description: Compliant case for MISRA C:2025 Rule 5.3 (R065).
********************************************************************************
*/

/* R065 compliant: every inner declaration has a name of its own, so nothing is
   hidden.

   Two things the rule deliberately does not reach. C keeps structure, union and
   enumeration tags in a name space of their own, so a tag may share a spelling with
   an object without hiding it. And two sibling blocks are not nested in each other,
   so the same name may be used in both. */
static int g_total;                         //@ R207

struct count
{
    int value;                              //@ R207
};

static int accumulate(const int *values, int limit); //@ R207 R207 R207
static int accumulate(const int *values, int limit) //@ R207 R207 R207
{
    int running = 0;                        //@ R207
    int index   = 0;                        //@ R207

    /* 'count' names a tag in the outer scope, not an ordinary identifier. */
    int count = limit;                      //@ R207

    for (index = 0; index < count; index++)
    {
        int element = values[index];        //@ R207

        running = running + element;
    }

    return running + g_total;
}

static int siblings(int flag);              //@ R207 R207
static int siblings(int flag)               //@ R207 R207
{
    int result = 0;                         //@ R207

    {
        int scratch = 1;                    //@ R207

        result = result + scratch;
    }

    {
        /* A different block, not an inner one: nothing is hidden. */
        int scratch = 2;                    //@ R207

        result = result + scratch;
    }

    return result + flag;
}
