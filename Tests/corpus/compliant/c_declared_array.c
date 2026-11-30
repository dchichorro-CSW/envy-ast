/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_declared_array.c
* Description: Compliant case for MISRA C:2025 Rule 18.9 (R130).
********************************************************************************
*/

/* R130 compliant: arrays that belong to declared objects, whose lifetime outlasts
   the expression, so a pointer to them is sound. Reading an element of a returned
   structure through the subscript operator is the rule's own exception. */
#include "c_declared_array.h"

struct Holder
{
    int values[4];                          //@ R207
    int count;                              //@ R207
};


static const int *from_object(const struct Holder *holder); //@ R207
static const int *from_object(const struct Holder *holder) //@ R207
{
    return holder->values;
}

static int from_local(void);                //@ R207
static int from_local(void)                 //@ R207
{
    struct Holder local = { { 1, 2, 3, 4 }, 4 };
    const int    *p     = local.values;     //@ R207

    return p[0];
}

/* Permitted: the array is the immediate operand of a subscript, and the result is
   only read. */
static int peek(void);                      //@ R207
static int peek(void)                       //@ R207
{
    return make().values[1];
}
