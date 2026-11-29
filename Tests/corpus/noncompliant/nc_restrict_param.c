/* R031 non-compliant: function parameters declared with the restrict qualifier.
   Each restrict parameter is a separate declaration, so each is flagged. */
static void user_copy(char *restrict dst, const char *restrict src, unsigned n);   //@ R031 R031 R207
static void user_copy(char *restrict dst,          //@ R031 R086
               const char *restrict src,    //@ R031
               unsigned n)                  //@ R207
{
    (void)dst;
    (void)src;
    (void)n;
}
