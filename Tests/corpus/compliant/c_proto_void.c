/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_proto_void.c
* Description: Compliant case for MISRA C:2025 Rule 8.2 (R034).
********************************************************************************
*/

/* R034 compliant: a function taking no parameters is written with 'void'. */
static int current_time(void);              //@ R207

static int now(void);                       //@ R207
static int now(void)                        //@ R207
{
    return current_time();
}
