/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_init_chained_designator.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.6 (R094).
********************************************************************************
*/

/* R094 non-compliant: a designator naming an element inside a sub-object mixed with
   values given by position, which Rule 9.6 forbids — it is then ambiguous whether the
   next value continues inside the sub-object or resumes at the outer level. */
struct Inner
{
    int a;                                  //@ R207
    int b;                                  //@ R207
};

struct Outer
{
    struct Inner in;
    int          z;                         //@ R207
};

struct Grid
{
    int cell[2][2];                         //@ R207
};

static struct Outer g_mixed = {.in.a = 1, 2};          //@ R094 R090

static struct Outer g_mixed2 = {.in.b = 4, 5};         //@ R094

static struct Grid g_grid = {.cell[0][0] = 1, 2};      //@ R094 R090 R091
