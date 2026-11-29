/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user.c
* Description: Source file of the whole-program case nc_tentative_in_header.
********************************************************************************
*/

#include "shared.h"

extern int bump_counter(void);   //@ R088 R207

int bump_counter(void)   //@ R207
{
    shared_counter = shared_counter + 1;
    return shared_counter;
}
