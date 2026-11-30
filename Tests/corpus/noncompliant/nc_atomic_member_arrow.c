/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_atomic_member_arrow.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.6 (R046).
********************************************************************************
*/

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
