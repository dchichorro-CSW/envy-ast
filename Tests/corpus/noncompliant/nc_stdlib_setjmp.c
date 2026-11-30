/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stdlib_setjmp.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.4 (R151).
********************************************************************************
*/

/* R151 non-compliant: includes and uses the non-local jump facility, which
   Rule 21.4 forbids. setjmp is a macro in the library, so that use is caught by
   the preprocessor layer rather than by the AST. */
#include <setjmp.h>          //@ R151

static jmp_buf g_env;

static int arm_recovery(void);              //@ R207
static int arm_recovery(void)               //@ R207
{
    return setjmp(g_env);    //@ R151
}

static void recover(int code);              //@ R207
static void recover(int code)               //@ R207
{
    if (code != 0)
    {
        longjmp(g_env, code);   //@ R151
    }
}
