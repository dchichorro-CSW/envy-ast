/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: fdef.c
* Description: Source file of the whole-program case nc_decl_func_two_files.
********************************************************************************
*/

/* The single definition of worker. */
int worker(int x);   //@ R088 R207 R207

int worker(int x)                           //@ R207 R207
{
    return x;
}
