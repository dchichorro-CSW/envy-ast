/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: fb.c
* Description: Source file of the whole-program case nc_decl_func_two_files.
********************************************************************************
*/

/* A second, separate declaration of worker. */
int worker(int x);   //@ R088 R207 R207

int rb(void);   //@ R088 R207

int rb(void)                                //@ R207
{
    return worker(2);
}
