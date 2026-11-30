/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_atomic_whole.c
* Description: Compliant case for MISRA C:2025 Rule 12.6 (R046).
********************************************************************************
*/

/* R046 compliant: the atomic object is read and written only as a whole (via
   assignment); the member access is on a non-atomic local copy. */
typedef struct
{
    int a;                                  //@ R207
    int b;                                  //@ R207
} data_t;

static _Atomic data_t g_data;

static void update(void);
static void update(void)
{
    data_t local;
    local   = g_data; /* whole-object load */
    local.b = 5;      /* member access on the non-atomic copy — fine */
    g_data  = local;  /* whole-object store */
}
