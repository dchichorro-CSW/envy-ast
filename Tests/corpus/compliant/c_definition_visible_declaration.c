/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_definition_visible_declaration.c
* Description: Compliant case for MISRA C:2025 Rule 8.4 (R042).
********************************************************************************
*/

/* R042 (8.4) compliant: a declaration at file scope visible where each definition
   stands, whatever block-scope declarations sit between them -- the whole chain is
   asked, not its nearest link. A tentative definition followed by the real one acts as
   the declaration, and the block-scope declarations here are only Rule 8.19's concern. */
#include "c_definition_visible_declaration.h"

int32_t tentative_then_defined;

static int32_t caller(void);
static int32_t caller(void)
{
    extern int32_t file_first(void);                //@ R088

    return file_first() + tentative_then_defined;
}

int32_t file_first(void)
{
    return caller();
}

int32_t tentative_then_defined = 4;

int32_t block_then_file(void)
{
    extern int32_t block_then_file_object;          //@ R088

    return block_then_file_object;
}

int32_t block_then_file_object = 5;
