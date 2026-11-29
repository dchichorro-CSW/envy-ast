/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: beta.c
* Description: Source file of the whole-program case c_name_unique.
********************************************************************************
*/

#include "shared.h"

int beta_perimeter(void)   //@ R207
{
    Frame frame;
    Width span;

    frame.columns = 4U;
    frame.rows    = 2U;
    span          = frame.columns + frame.rows;
    span          = span * 2U;

    return (int)span;
}
