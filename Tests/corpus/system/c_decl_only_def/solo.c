/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: solo.c
* Description: Source file of the whole-program case c_decl_only_def.
********************************************************************************
*/

/* R041 compliant: the object's only non-defining declaration sits in the very file
   that defines it — Rule 8.4 wants it there, and 8.5 excludes a defining file from
   its count, so nothing is scattered across files. */
extern int local_global;   //@ R088 R207
int local_global = 0;                       //@ R207

int use(void);   //@ R088 R207

int use(void)                               //@ R207
{
    return local_global;
}
