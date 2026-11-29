/* R024 compliant: the function returns to its caller normally. */
static void store(int *p, int v);           //@ R207 R207
static void store(int *p, int v)            //@ R207 R207
{
    *p = v;
}
