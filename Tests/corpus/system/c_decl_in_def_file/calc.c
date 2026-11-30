/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: calc.c
* Description: Source file of the whole-program case c_decl_in_def_file.
********************************************************************************
*/

/* The amalgamation shape: the prototype written in the defining file itself, not
   brought in from the header. It repeats nothing this unit has seen, so Rule 8.5
   has no second declaration here to point at. (Including api2.h and then repeating
   the prototype is a repeat, and is nc_decl_repeated_in_def_file.) */
int calc(int x);   //@ R088 R207 R207

int calc(int x)   //@ R207 R207
{
    return x + 1;
}
