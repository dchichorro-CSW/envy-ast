/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_function_types_unnamed.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.2 (R034).
********************************************************************************
*/

/* R034 (8.2) non-compliant: function TYPES that are not in prototype form with named
   parameters, wherever a declarator writes one -- the rule's title is about function
   types, and its second block of examples is exactly a pointer to a function declared
   without a prototype and a typedef of a function type with an unnamed parameter. A
   member, a callback parameter, an array of pointers, a function's own return type and
   a type in a cast or sizeof are each a declarator that can hold one. */
#include <stddef.h>
#include <stdint.h>

typedef void (*callback_t)(int32_t);                //@ R034

typedef int16_t (*old_style_t)();                   //@ R034

struct operations
{
    int32_t (*no_prototype)();                      //@ R034
    void    (*unnamed)(int32_t);                    //@ R034
    void    (*table[2])(int32_t, int32_t);          //@ R034
};

static int16_t (*g_old)();                          //@ R034

static void register_callback(void (*cb)(int32_t)); //@ R034
static void register_callback(void (*cb)(int32_t))  //@ R034
{
    (void)cb;
}

static int32_t (*select_operation(int32_t key))(int32_t); //@ R034
static int32_t (*select_operation(int32_t key))(int32_t)  //@ R034
{
    (void)key;

    return NULL;
}

static uint32_t measure(void);
static uint32_t measure(void)
{
    uint32_t size = ( uint32_t ) sizeof( int32_t (*)() ); //@ R034

    g_old = ( int16_t (*)() ) g_old;                 //@ R034
    register_callback(NULL);
    (void)select_operation(1);

    return size;
}
