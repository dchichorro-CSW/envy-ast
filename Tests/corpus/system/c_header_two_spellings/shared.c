/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.c
* Description: Source file of the whole-program case c_header_two_spellings.
********************************************************************************
*/

/* The single definition. */
#include "sub/shared.h"

int shared_get(int value)   //@ R207 R207
{
    return value;
}
