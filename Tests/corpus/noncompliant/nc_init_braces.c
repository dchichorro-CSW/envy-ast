/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_init_braces.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.2 (R090).
********************************************************************************
*/

/* R090 non-compliant: sub-object initializers written without braces, which Rule 9.2
   forbids — the values are matched to members positionally by rules that are easy to
   misread, so one can land in a different member than it appears to. */
struct Point
{
    int x;                                  //@ R207
    int y;                                  //@ R207
};

struct Outer
{
    struct Point corner;
    int          weight;                    //@ R207
};

static int g_grid[2][2] = {1, 2, 3, 4};             //@ R090 R207

static struct Point g_points[2] = {1, 2, 3, 4};     //@ R090

static struct Outer g_outer = {1, 2, 3};            //@ R090
