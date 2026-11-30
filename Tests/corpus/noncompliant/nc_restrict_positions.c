/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_restrict_positions.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.14 (R031).
********************************************************************************
*/

/* R031 (8.14) non-compliant: the restrict qualifier in the positions it was missed in.
   The rule makes no exception for any of them: a typedef, a structure or union member,
   an array parameter written `a[ restrict 4 ]` (the qualifier on the index, which the
   adjusted pointer type keeps under its sugar), the return type of a function a pointer
   points at, and a type named in a cast, a sizeof or a compound literal. */
#include <stdint.h>

#define QUALIFY restrict

typedef int32_t* restrict pointer_t;                //@ R031

struct pair
{
    int32_t* restrict first;                        //@ R031
    int32_t* QUALIFY  second;                       //@ R031
};

static int32_t* restrict (*g_maker)(void);          //@ R031

static void fill(int32_t values[restrict 4], int32_t count); //@ R031
static void fill(int32_t values[restrict 4], int32_t count)  //@ R031
{
    values[0] = count;
}

static uint32_t named_types(int32_t* source);
static uint32_t named_types(int32_t* source)
{
    int32_t* cast    = ( int32_t* restrict ) source; //@ R031
    uint32_t size    = ( uint32_t ) sizeof( int32_t* restrict ); //@ R031
    int32_t* literal = ( ( int32_t* restrict[1] ){ source } )[0]; //@ R031

    fill(cast, 1);
    fill(literal, 2);
    (void)g_maker;

    return size;
}
