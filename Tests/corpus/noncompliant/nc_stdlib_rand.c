/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stdlib_rand.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.24 (R171).
********************************************************************************
*/

/* R171 non-compliant: uses the Standard Library random number generator, whose
   sequence quality the Standard does not promise — Rule 21.24 forbids it. */
#include <stdlib.h>

static int roll_die(void);                  //@ R207
static int roll_die(void)                   //@ R207
{
    srand(1234U);        //@ R171

    return rand() % 6;   //@ R171
}

static int pick_two(void);                  //@ R207
static int pick_two(void)                   //@ R207
{
    int first  = rand();   //@ R171 R207
    int second = rand();   //@ R171 R207

    return first + second;
}
