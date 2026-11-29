/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_funcptr_cond.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.12 (R025).
********************************************************************************
*/

/* R025 non-compliant: a bare function name tested as a truth value. It also
   trips R030 (14.4 — a function pointer is not essentially Boolean) and R029
   (14.3 — a function's address is always non-null, so the test is invariant). */
static void feature(void);
static void feature(void) {}
static int enabled(void);                   //@ R207
static int enabled(void)                    //@ R207
{
    int r = 0;                              //@ R207
    if (feature)  //@ R025 //@ R029 //@ R030
    {
        r = 1;
    }
    return r;
}
