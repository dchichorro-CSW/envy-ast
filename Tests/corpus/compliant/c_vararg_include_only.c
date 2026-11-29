/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_vararg_include_only.c
* Description: Compliant case for MISRA C:2025 Rule 17.1 (R015).
********************************************************************************
*/

/* R015: <stdarg.h> is included and nothing it declares is used. That was compliant under
   C:2012, which forbade only the features, and is not under C:2025, whose Rule 17.1 forbids
   the #include as well and marks it in its own example. Kept here, under its old name, as
   the case that pins the change: the include is reported and nothing else in the file is. */
#include <stdarg.h> //@ R015
static int add(int a, int b);               //@ R207 R207 R207
static int add(int a, int b)                //@ R207 R207 R207
{
    return a + b;
}
