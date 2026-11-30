/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pointer_member_origin.c
* Description: Non-compliant case for MISRA C:2025 Rules 18.3 and 18.2 (R124, R123).
********************************************************************************
*/

/* R124 and R123 (18.3, 18.2) non-compliant: addresses of members of two different
   objects. A member selected with '.' is part of the object that holds it, so '&a.low'
   and '&b.high' address two different objects however alike the two declarations are,
   and ordering or subtracting them has no defined meaning. An array member that decays
   to a pointer is the same address by another spelling, and so is a pointer
   initialised from a member's address. */
#include <stddef.h>
#include <stdint.h>

struct range
{
    int32_t low;
    int32_t high;
    int32_t marks[4];
};

struct cell
{
    int32_t value;
};

static int32_t member_origins(void);
static int32_t member_origins(void)
{
    struct range   a          = { 0, 0, { 0 } };
    struct range   b          = { 0, 0, { 0 } };
    struct cell    left[2]    = { { 0 }, { 0 } };
    struct cell    right[2]   = { { 0 }, { 0 } };
    const int32_t* from_a     = &a.low;
    int32_t        result     = 0;
    ptrdiff_t      difference = 0;

    if (&a.low > &b.high)                    //@ R124
    {
        result = 1;
    }

    if (a.marks < b.marks)                   //@ R124
    {
        result = 2;
    }

    if (from_a <= &b.high)                   //@ R124
    {
        result = 3;
    }

    if (&left[1].value >= &right[0].value)   //@ R124
    {
        result = 4;
    }

    difference = &a.marks[2] - &b.marks[0];  //@ R123

    return result + (int32_t)difference;
}
