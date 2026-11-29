/* R032 compliant: a static, non-inline function is fine — 8.10 is about inline. */
static int next_value(int x)                //@ R207 R207
{
    return x + 1;
}

static int step(int x);                     //@ R207 R207
static int step(int x)                      //@ R207 R207
{
    return next_value(x);
}
