/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_null_pointer_forms.c
* Description: Compliant case for MISRA C:2025 Rule 11.9 (R111).
********************************************************************************
*/

/* R111 (11.9) compliant: the forms of a null pointer the rule permits.

   The initializer '{ 0 }' for an aggregate or a union that holds pointers is the rule's
   own exception, nested in a larger list and in a compound literal alike. A zero that
   is the operand of an explicit cast to a pointer type is not in any of the contexts
   the amplification lists -- the standard's reason for passing '( void *) 0' holds for
   every pointer type -- and whether the cast itself is allowed is Rule 11.4's question,
   whose exception 1 answers it. */
#include <stddef.h>
#include <stdint.h>

typedef void (*handler_t)(void);

struct holder
{
    int32_t* pointer;
    int32_t  count;
};

union either                                        //@ R133
{
    int32_t* pointer;
    int32_t  count;
};

struct pair_of
{
    union either first;
    union either second;
    int32_t      tail;
};

static struct holder   g_holder  = { 0 };
static union either    g_either  = { 0 };
static int32_t*        g_many[3] = { 0 };
static struct pair_of  g_pair    = { { 0 }, { 0 }, 1 };
static int32_t*        g_cast    = ( int32_t* ) 0;
static handler_t       g_handler = ( handler_t ) 0;
static int32_t*        g_null    = NULL;

static int32_t null_forms(const int32_t* p);
static int32_t null_forms(const int32_t* p)
{
    struct holder local = ( struct holder ){ 0 };
    int32_t       found = 0;

    if (p == ( const int32_t* ) 0)
    {
        found = 1;
    }
    if (p != NULL)
    {
        found = 2;
    }

    local.count = found;

    return local.count + g_holder.count + g_either.count + g_pair.tail +
           ((g_many[0] == NULL) ? 1 : 0) + ((g_cast == NULL) ? 1 : 0) +
           ((g_handler == NULL) ? 1 : 0) + ((g_null == NULL) ? 1 : 0);
}
