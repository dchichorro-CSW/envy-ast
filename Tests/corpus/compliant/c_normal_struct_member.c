/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_normal_struct_member.c
* Description: Compliant case for MISRA C:2025 Rule 12.6 (R046).
********************************************************************************
*/

/* R046 compliant: member access on an ordinary, non-atomic struct is fine. */
typedef struct
{
    int a;                                  //@ R207
    int b;                                  //@ R207
} cfg_t;

static cfg_t g_cfg;

static void set_a(int v);                   //@ R207
static void set_a(int v)                    //@ R207
{
    g_cfg.a = v;
}
