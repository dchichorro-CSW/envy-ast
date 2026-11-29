/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: beta.c
* Description: Source file of the whole-program case c_interface_consistent.
********************************************************************************
*/

/* A second unit that reads the shared array, so it is genuinely shared across the
   program and Rules 8.7 and 8.9 stay out of a fixture about Rule 8.3. */
#include "api.h"

int beta_char(void);   //@ R088 R207

int beta_char(void)   //@ R207
{
    return (int)ident[0];
}
