/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: def.c
* Description: Source file of the whole-program case nc_decl_two_files.
********************************************************************************
*/

/* The single definition of shared (not a non-defining declaration, so it does not
   count toward 8.5). */
extern int shared;   //@ R088 R207
int shared = 0;                             //@ R207
