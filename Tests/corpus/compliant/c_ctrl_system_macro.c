/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ctrl_system_macro.c
* Description: Compliant C case: control system macro.
********************************************************************************
*/

/* R027/R028/R029/R030/R072 compliant: control statements, and the declarations inside them,
   that a system header's macros spell. Each is expanded on a line of this file, and each is
   the library's writing rather than the project's: FD_SET's 'do { ... } while ( 0, 0 )',
   a switch the macro picks its store by, <sys/queue.h>'s safe traversal with an assignment
   in its second clause and a scan with no second clause at all, a floating ramp, and two
   locals named with the implementation's reserved spellings. Until 2026-10-17 the first
   two were Rule 14.3 findings at every use, the traversal and the scan Rule 14.2 ones, the
   ramp a Rule 14.1 one, every 'while ( 0 )' a Rule 14.4 one and the two names Rule 5.10
   ones. A loop the project writes itself, with a system macro as its condition, is still
   the project's (nc_ctrl_system_macro_condition). */
#include <stddef.h>
#include <stdint.h>
#include "c_ctrl_system_macro.h"

typedef float float32_t;

static uint32_t walk(struct sys_node *head, int32_t *p, int32_t *q);
static uint32_t walk(struct sys_node *head, int32_t *p, int32_t *q)
{
    struct sys_node *n = NULL;
    struct sys_node *t = NULL;
    uint32_t         c = 0U;
    float32_t        x = 0.0f;
    int32_t          a = 1;
    int32_t          b = 2;

    SYS_CLEAR(*p);
    SYS_STORE(q, 1);
    SYS_FOREACH_SAFE(n, head, t)
    {
        c++;
    }
    SYS_SCAN(n, head)
    {
        if (n == NULL)
        {
            break;
        }
    }
    SYS_RAMP(x);
    SYS_SWAP(a, b);
    SYS_COUNT(4U, c);

    return (a < b) ? c : (c + 1U);
}
