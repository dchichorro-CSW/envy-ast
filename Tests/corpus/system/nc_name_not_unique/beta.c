/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: beta.c
* Description: Source file of the whole-program case nc_name_not_unique.
********************************************************************************
*/

/* The second declaration of each name — what makes the pair non-unique. */
typedef unsigned short Width;   //@ R068 R207

struct Frame   //@ R069
{
    Width rows;
};

extern int beta_size(void);   //@ R088 R207

int beta_size(void)                         //@ R207
{
    struct Frame frame;

    frame.rows = 2U;

    return (int)frame.rows;
}
