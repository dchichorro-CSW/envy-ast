/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: owner.c
* Description: Source file of the whole-program case c_extern_in_header.
********************************************************************************
*/

#include "shared.h"

int shared_counter = 0;   //@ R207

int read_counter(void)   //@ R207
{
    return shared_counter;
}
