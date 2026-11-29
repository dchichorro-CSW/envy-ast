/* R046 non-compliant: reaching a member of an atomic struct through a pointer. */
typedef struct
{
    int lo;                                 //@ R207
    int hi;                                 //@ R207
} range_t;

static int read_lo(_Atomic range_t *r);     //@ R207
static int read_lo(_Atomic range_t *r)   //@ R086 R207
{
    return r->lo;   //@ R046
}
