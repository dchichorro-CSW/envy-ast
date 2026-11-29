/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stdlib_macro_alias.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.3 (R150).
********************************************************************************
*/

/* R150 non-compliant: a macro standing in for a forbidden function is still a use
   of it — the rule forbids expanding a macro of that name. Nothing survives into
   the AST here (the expansion calls a project function), so this case exists only
   at the preprocessor level. */
static void* my_alloc(unsigned long bytes); //@ R207

#define malloc(bytes) my_alloc(bytes)   //@ R149

static void* take_bytes(unsigned long bytes); //@ R207
static void* take_bytes(unsigned long bytes) //@ R207
{
    return malloc(bytes);   //@ R150
}

static void* take_fixed(void);
static void* take_fixed(void)
{
    return malloc(64U);     //@ R150
}
