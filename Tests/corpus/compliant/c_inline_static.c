/* R032 compliant: a static inline function keeps its definition local to the file. */
static inline int square(int x)             //@ R207 R207
{
    return x * x;
}

static int use(int x);                      //@ R207 R207
static int use(int x)                       //@ R207 R207
{
    return square(x);
}
