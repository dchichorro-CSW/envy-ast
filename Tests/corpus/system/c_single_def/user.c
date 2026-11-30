/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user.c
* Description: Source file of the whole-program case c_single_def.
********************************************************************************
*/

/* Declares g_value (defined in impl.c) and uses it — a declaration, not a second
   definition, so 8.6 is satisfied. Two functions read it, because an object only one
   function ever touches is Rule 8.9's finding and would obscure what this tests. */
extern int g_value;   //@ R088 R207

int read_value(void);   //@ R088 R207
int scaled_value(void);   //@ R088 R207

int read_value(void)                        //@ R207
{
    return g_value;
}

int scaled_value(void)                      //@ R207
{
    return g_value * 2;
}
