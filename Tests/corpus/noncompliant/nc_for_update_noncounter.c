/* R028 non-compliant: the update clause advances a pointer that the loop
   condition never tests, so it is not the loop counter — only 'i' is. */
static void copy_n(int *dst, const int *src, int n); //@ R207 R207 R207
static void copy_n(int *dst, const int *src, int n) //@ R207 R207 R207
{
    int  i;                                 //@ R207
    int *p = dst;                           //@ R207
    for (i = 0; i < n; i++, p++)   //@ R028 R045 R118
    {
        *p = src[i];
    }
}
