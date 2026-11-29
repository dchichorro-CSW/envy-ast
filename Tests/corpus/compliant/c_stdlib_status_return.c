/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stdlib_status_return.c
* Description: Compliant case for MISRA C:2025 Rule 21.8 (R155).
********************************************************************************
*/

/* R155 compliant: a failure is reported back to the caller as a status value
   instead of ending the program, which is what Rule 21.8 asks for. */
static int process(int code);               //@ R207 R207
static int process(int code)                //@ R207 R207
{
    int status = 0;                         //@ R207

    if (code < 0)
    {
        status = -1;
    }

    return status;
}
