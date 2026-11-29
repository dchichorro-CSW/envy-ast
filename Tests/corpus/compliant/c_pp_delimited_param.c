/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_delimited_param.c
* Description: Compliant case for MISRA C:2025 Rule 20.7 (R141).
********************************************************************************
*/

/* R141 compliant: every parameter whose expansion forms an expression is delimited,
   and one that is not an expression at all.

   Delimiting is wider than parentheses -- the standard allows brackets, braces and
   commas too, which is why CALL below is compliant with no parentheses of its own,
   and why GET_MEMBER's member name needs none. */

#define M2(x, y)            ( ( x ) * ( y ) )
#define CALL(a, i)          use2( a[ i ], i )
#define GET_MEMBER(s, m)    ( s ).m

struct point { int minval; };               //@ R207

static int use2(int value, int index);      //@ R207 R207 R207
static int use2(int value, int index)       //@ R207 R207 R207
{
    return value + index;
}

static int probe(struct point s1, const int *table, int index); //@ R207 R207 R207
static int probe(struct point s1, const int *table, int index) //@ R207 R207 R207
{
    return M2(1, 2) + CALL(table, index) + GET_MEMBER(s1, minval);
}
