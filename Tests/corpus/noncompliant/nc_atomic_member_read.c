/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_atomic_member_read.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.6 (R046).
********************************************************************************
*/

/* R046 non-compliant: reading a member of an atomic struct directly. */
typedef struct
{
    int x;                                  //@ R207
    int y;                                  //@ R207
} point_t;

static _Atomic point_t g_pos;

static int get_x(void);                     //@ R207
static int get_x(void)                      //@ R207
{
    return g_pos.x;   //@ R046
}
