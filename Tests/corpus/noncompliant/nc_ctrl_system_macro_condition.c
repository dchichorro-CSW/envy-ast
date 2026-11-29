/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ctrl_system_macro_condition.c
* Description: Non-compliant C case: control system macro condition.
********************************************************************************
*/

/* R028/R029/R030/R072 non-compliant: statements and a declaration the project writes itself,
   with a system header's macros inside them. The loop is the project's, so its condition
   and its clauses are the project's to make compliant whatever macros spell them -- and a
   name the project passes to a macro that declares it is spelled in the project's own file.
   Only a statement or a declaration the macro itself writes is the library's
   (c_ctrl_system_macro). */
#include <stddef.h>
#include <stdint.h>
#include "nc_ctrl_system_macro_condition.h"

static uint32_t own(struct lib_node *head, volatile const uint32_t *flag);
static uint32_t own(struct lib_node *head, volatile const uint32_t *flag)
{
    uint32_t         r = 0U;
    struct lib_node *n = NULL;

    while (LIB_ALWAYS)                              //@ R029
    {
        if (*flag != 0U)
        {
            break;
        }
    }
    do                                              //@ R029 R030
    {
        r++;
    } while (LIB_NEVER);
    for (n = LIB_FIRST(head);; n = LIB_NEXT(n))     //@ R028
    {
        if (n == NULL)
        {
            break;
        }
    }
    {
        LIB_ZERO(__mine);                           //@ R072
        r = r + (uint32_t)__mine;
    }

    return r;
}
