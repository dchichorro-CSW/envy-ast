/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: alpha.c
* Description: Source file of the whole-program case nc_name_not_unique.
********************************************************************************
*/

/* R068 / R069: the same typedef name and the same tag name are declared in two
   source files rather than once in a shared header. Each file compiles on its own;
   only comparing them across the program shows the reuse. */
typedef unsigned int Width;   //@ R068 R207

struct Frame   //@ R069
{
    Width columns;
};

extern int alpha_size(void);   //@ R088 R207

int alpha_size(void)                        //@ R207
{
    struct Frame frame;

    frame.columns = 4U;

    return (int)frame.columns;
}
