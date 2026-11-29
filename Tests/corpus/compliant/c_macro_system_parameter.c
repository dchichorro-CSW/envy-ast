/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_macro_system_parameter.c
* Description: Compliant case for MISRA C:2025 Rule 5.4 (R066).
********************************************************************************
*/

/* R066 compliant, and a permanent guard against a false positive that a literal
   reading of Rule 5.4 produces.

   The rule compares a new macro's name against the macros "currently defined" and
   their parameters. Taken to include the implementation's own headers, that reports
   ordinary project names: the MSVC SAL annotation headers that <stddef.h> drags in
   define hundreds of function-like macros with parameters called 'n', 'size',
   'count', 'type', 'expr' and 'cond', and every name below collided with one.

   Such a finding is unactionable — the clashing name lives in a header Rule 5.10
   reserves to the implementation — and it would come and go with the platform
   rather than with the code. Only macros the project itself defines are compared.
   None of the definitions here may be reported. */

#include <stddef.h>

#define n       16
#define x       1
#define s       2
#define v       5
#define t       6
#define type    int
#define size    8
#define count   9
#define ptr     0
#define expr    17
#define cond    18

static int probe(void);                     //@ R207
static int probe(void)                      //@ R207
{
    return n + x + s + v + t + size + count + ptr + expr + cond + (int) sizeof(type);
}
