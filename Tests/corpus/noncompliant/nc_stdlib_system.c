/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stdlib_system.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.21 (R168).
********************************************************************************
*/

/* R168 non-compliant: hands a command to the execution environment through the
   Standard Library, which Rule 21.21 forbids. */
#include <stdlib.h>

static int run_command(const char* command); //@ R207
static int run_command(const char* command) //@ R207
{
    return system(command);   //@ R168
}

static int run_fixed(void);                 //@ R207
static int run_fixed(void)                  //@ R207
{
    return system("dir");     //@ R168
}

static int run_twice(const char* command);  //@ R207
static int run_twice(const char* command)   //@ R207
{
    int first  = system(command);   //@ R168 R207
    int second = system(command);   //@ R168 R207

    return first + second;
}
