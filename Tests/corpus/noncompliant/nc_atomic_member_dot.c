/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_atomic_member_dot.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.6 (R046).
********************************************************************************
*/

/* R046 non-compliant: writing a member of an atomic struct directly with '.'. */
typedef struct
{
    unsigned char a;                        //@ R207
    unsigned char b;                        //@ R207
} pair_t;

static _Atomic pair_t g_state;

static void set_b(void);
static void set_b(void)
{
    g_state.b = 43U;   //@ R046
}
