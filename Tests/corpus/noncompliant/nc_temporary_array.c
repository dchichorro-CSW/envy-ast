/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_temporary_array.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.9 (R130).
********************************************************************************
*/

/* R130 non-compliant: an array that is part of a value rather than of a declared
   object. Such an array has temporary lifetime, so a pointer obtained from it
   expires almost at once and writing through it modifies storage with no
   persistent existence.

   The subscript form is the rule's own exception, but only for reading: using it
   to produce a modifiable lvalue is forbidden separately. */
#include "nc_temporary_array.h"

struct Holder
{
    int values[4];   //@ R207
    int count;   //@ R207
};


static const int *leak(void);   //@ R207
static const int *leak(void)   //@ R207
{
    return make().values;   //@ R130
}

static int hand_on(void);   //@ R207
static int hand_on(void)   //@ R207
{
    /* Passing it to a function is the same conversion. */
    return first_of(make().values);   //@ R130
}

static void overwrite(void);
static void overwrite(void)
{
    make().values[0] = 1;   //@ R130
}
