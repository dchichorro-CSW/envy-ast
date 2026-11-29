/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_unwritten_member_guarded.c
* Description: Compliant case for MISRA C:2025 Rule 9.1 (R089).
********************************************************************************
*/

/*
 * R089 compliant — MISRA C:2025 Rule 9.1, the member-level clause, where a member of
 * the same aggregate decides whether the unwritten member is read: a flag tested by
 * an if, by a macro accessor's '?:', and by an if with an else. Each flag is
 * set so that the read never runs. Whether it does is a question about values, and
 * nothing is said where any condition in the function reads the aggregate (since
 * 2026-10-17; each of these was a Mandatory finding before). MISRA C++ Rule 11.6.2
 * asks the same through the twin.
 */
#include <stdbool.h>
#include <stdint.h>

struct tagged
{
    bool    present;
    int32_t value;
};

#define TAGGED_VALUE(item) (((item).present) ? (item).value : 0)

static int32_t use(int32_t value);
static int32_t guarded_by_if(void);
static int32_t guarded_by_accessor(void);
static int32_t guarded_by_return(void);

static int32_t guarded_by_if(void)
{
    struct tagged item;
    int32_t       result = 0;

    item.present = false;
    if (item.present)
    {
        result = use(item.value);
    }

    return result;
}

static int32_t guarded_by_accessor(void)
{
    struct tagged item;

    item.present = false;

    return TAGGED_VALUE(item);
}

static int32_t guarded_by_return(void)
{
    struct tagged item;
    int32_t       result = 0;

    item.present = false;
    if (item.present)
    {
        result = use(item.value);
    }
    else
    {
        result = 1;
    }

    return result;
}
