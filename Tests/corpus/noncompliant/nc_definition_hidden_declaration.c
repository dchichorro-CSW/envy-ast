/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_definition_hidden_declaration.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.4 (R042).
********************************************************************************
*/

/* R042 (8.4) non-compliant: a definition whose only earlier declaration was at BLOCK
   scope, inside another function. That declaration went out of scope with its block, so
   none is visible where the definition stands -- the rule's title -- and nothing checks
   the definition against what its caller was told. It is in Clang's redeclaration
   chain all the same, which is how it passed until 2026-10-16. */
#include <stdint.h>

static int32_t caller(void);
static int32_t caller(void)
{
    extern int32_t hidden_function(void);           //@ R088
    extern int32_t hidden_object;                   //@ R088
    extern int32_t tentative_object;                //@ R088

    return hidden_function() + hidden_object + tentative_object;
}

int32_t hidden_function(void)                       //@ R042
{
    return caller();
}

int32_t hidden_object = 3;                          //@ R042

int32_t tentative_object;                           //@ R042
