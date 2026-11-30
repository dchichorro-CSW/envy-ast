/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: owner.c
* Description: Source file of the whole-program case nc_tentative_in_header.
********************************************************************************
*/

#include "shared.h"

int read_counter(void)   //@ R207
{
    return shared_counter;
}
