/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user.c
* Description: Source file of the whole-program case c_align_header_ok.
********************************************************************************
*/

/* A second translation unit that shares the object the header declares. Without
   this, shared_grid is defined and never referenced, and 8.7 would rightly ask why
   it has external linkage at all. */
#include "grid.h"

int grid_first(void);   //@ R088 R207
int grid_second(void);   //@ R088 R207

int grid_first(void)   //@ R207
{
    return shared_grid[0];
}

int grid_second(void)   //@ R207
{
    return shared_grid[1];
}
