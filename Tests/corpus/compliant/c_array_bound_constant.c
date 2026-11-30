/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_array_bound_constant.c
* Description: Compliant case for MISRA C:2025 Rule 18.1 (R122).
********************************************************************************
*/

/* R122 compliant: every constant subscript lands inside the array. An index the
   compiler cannot evaluate is left alone — that is the undecidable half of the rule,
   and guessing at it would report correct code. */

static int first_and_last(void);   //@ R207
static int first_and_last(void)   //@ R207
{
    int values[10] = { 0 };   //@ R207

    return values[0] + values[9];
}

static int computed_index(int where);   //@ R207 R207
static int computed_index(int where)   //@ R207 R207
{
    int values[10] = { 0 };   //@ R207

    /* Not a constant: nothing is claimed about where this lands. */
    return values[where];
}

static int through_a_parameter(const int* values, int where);   //@ R207 R207 R207
static int through_a_parameter(const int* values, int where)   //@ R207 R207 R207
{
    /* A parameter written as an array is rewritten to a pointer and carries no size,
       so there is no bound to check against. */
    return values[where];
}

static int one_past_the_end_pointer(void);   //@ R207
static int one_past_the_end_pointer(void)   //@ R207
{
    int  values[4] = { 0 };   //@ R207
    const int* end = &values[4];   //@ R207

    /* Creating a pointer to one beyond the end is well-defined and permitted; it is
       only reading there that is not. */
    return (end != &values[0]) ? values[3] : 0;
}

/* Arithmetic written out, and staying inside. Forming a pointer to one beyond the
   last element is well defined and is how the end of a range is named. */
static int inside_by_arithmetic(void);   //@ R207
static int inside_by_arithmetic(void)   //@ R207
{
    static int values[10] = { 0 };   //@ R207

    const int* first = values + 0;   //@ R125 R207
    const int* last  = values + 10;   //@ R125 R207

    return (int)(last - first);
}

/* A multidimensional array, with both bounds respected. */
static int inside_both_bounds(void);   //@ R207
static int inside_both_bounds(void)   //@ R207
{
    int grid[5][2] = { { 0, 0 } };   //@ R091 R207

    grid[0][0] = 1;
    grid[4][1] = 2;

    return grid[3][1];
}

/* A trailing one-element array member is the flexible-array idiom: the declared
   bound is a placeholder and the real allocation is larger, so nothing is claimed
   about an index into it. Lua and SQLite both write their strings this way, and
   reading the bound as a fact reported both of them. */
struct Row
{
    int  length;   //@ R207
    char text[1];
};

static char third_character(const struct Row* row);
static char third_character(const struct Row* row)
{
    return row->text[2];
}
