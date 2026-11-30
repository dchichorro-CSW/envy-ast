/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_array_bound_constant.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.1 (R122).
********************************************************************************
*/

/* R122 non-compliant: a constant subscript that lands outside the array its declaration
   gives. The index is written down and so is the bound, so this addresses storage
   outside the object every time it runs.

   The amplification draws one line this fixture turns on: creating a pointer to one
   beyond the end is permitted, but *reading* there is not — so a[10] on a ten-element
   array is a breach even though a + 10 would not be. */

static int read_past_the_end(void);   //@ R207
static int read_past_the_end(void)   //@ R207
{
    int values[10] = { 0 };   //@ R207

    /* One beyond the last element, and dereferenced. */
    return values[10];   //@ R122
}

static int read_well_past_the_end(void);   //@ R207
static int read_well_past_the_end(void)   //@ R207
{
    int values[4] = { 0 };   //@ R207

    return values[7];   //@ R122
}

static int read_before_the_start(void);   //@ R207
static int read_before_the_start(void)   //@ R207
{
    int values[4] = { 0 };   //@ R207

    return values[-1];   //@ R122
}

/* The arithmetic written out rather than subscripted. Forming a pointer one beyond
   the end is permitted, so only two beyond is a breach — and the same in reverse,
   since a pointer before the start is as invalid as one past the end. */
static int* form_a_pointer_past_the_end(void);   //@ R207
static int* form_a_pointer_past_the_end(void)   //@ R207
{
    static int values[10] = { 0 };   //@ R207

    int* one_beyond = values + 10;          /* permitted: well defined, never read */   //@ R086 R125 R207
    int* two_beyond = values + 11;   //@ R122 R125 R207
    int* before     = values - 1;   //@ R122 R125 R207

    return (one_beyond != 0) ? two_beyond : before;   //@ R111
}

/* A multidimensional array is several arrays, and the inner bound is the inner
   array's own. Five arrays of two here, so an index of 3 exceeds one of them. */
static int inner_bound(void);   //@ R207
static int inner_bound(void)   //@ R207
{
    int grid[5][2] = { { 0, 0 } };   //@ R091 R207

    grid[4][1] = 1;                         /* compliant: both bounds respected */

    return grid[2][3];   //@ R122
}
