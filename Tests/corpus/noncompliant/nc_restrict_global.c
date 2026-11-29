/* R031 non-compliant: a file-scope pointer declared with the restrict qualifier. */
static int *restrict g_cursor;   //@ R031 R207

static int head(void);                      //@ R207
static int head(void)                       //@ R207
{
    return (g_cursor != 0) ? g_cursor[0] : 0;   //@ R111
}
