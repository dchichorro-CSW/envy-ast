/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pointer_member_origin.c
* Description: Compliant case for MISRA C:2025 Rules 18.3 and 18.2 (R124, R123).
********************************************************************************
*/

/* R124 and R123 (18.3, 18.2) compliant: addresses of members within one object, and
   members reached through pointers. C asks of a comparison only that both pointers
   address the same object, and the members of one structure are that -- so '&r.low' and
   '&r.high' may be ordered, and two elements of one array member may be ordered or
   subtracted. A member reached with '->' belongs to whatever the pointer addresses,
   which these declarations do not say, so nothing is claimed about it. */
#include <stddef.h>
#include <stdint.h>

struct range
{
    int32_t low;
    int32_t high;
    int32_t marks[4];
};

static int32_t one_object(void);
static int32_t one_object(void)
{
    struct range   r      = { 0, 0, { 0 } };
    const int32_t* cursor = &r.marks[1];
    const int32_t* upper  = &r.high;
    const int32_t* last   = &r.marks[3];
    int32_t        result = 0;

    if (&r.low <= upper)
    {
        result = 1;
    }

    if (&r.marks[1] < last)
    {
        result = 2;
    }

    if (cursor < (r.marks + 4))              //@ R125
    {
        result = 3;
    }

    return result + (int32_t)(&r.marks[3] - cursor);
}

static int32_t through_pointers(const struct range* first, const struct range* second);
static int32_t through_pointers(const struct range* first, const struct range* second)
{
    struct range other  = { 0, 0, { 0 } };
    int32_t      result = 0;

    if (&first->low < &second->high)
    {
        result = 1;
    }

    if (&first->high > &other.low)
    {
        result = 2;
    }

    if (first->marks < second->marks)
    {
        result = 3;
    }

    return result;
}
