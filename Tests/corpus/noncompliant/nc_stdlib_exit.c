/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stdlib_exit.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.8 (R155).
********************************************************************************
*/

/* R155 non-compliant: uses the Standard Library termination functions, which
   Rule 21.8 forbids. Each function can still return, so the flow rules stay quiet
   and only the termination calls are reported. */
#include <stdlib.h>

static int check_and_exit(int code);        //@ R207 R207
static int check_and_exit(int code)         //@ R207 R207
{
    if (code < 0)
    {
        exit(1);       //@ R155
    }

    return code;
}

static int check_and_abort(int code);       //@ R207 R207
static int check_and_abort(int code)        //@ R207 R207
{
    if (code < 0)
    {
        abort();       //@ R155
    }

    return code;
}

static int check_and_quit(int code);        //@ R207 R207
static int check_and_quit(int code)         //@ R207 R207
{
    if (code < 0)
    {
        _Exit(2);      //@ R155
    }

    return code;
}

static int check_and_finish(int code);      //@ R207 R207
static int check_and_finish(int code)       //@ R207 R207
{
    if (code < 0)
    {
        quick_exit(3);  //@ R155
    }

    return code;
}
