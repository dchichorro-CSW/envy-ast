/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_function_types_named.c
* Description: Compliant case for MISRA C:2025 Rule 8.2 (R034).
********************************************************************************
*/

/* R034 (8.2) compliant: every function type in prototype form with every parameter
   named -- in typedefs, members, callback parameters, a function's return type and an
   object -- and a function declared THROUGH a typedef of a function type. That last one
   has no parameter list of its own; Clang synthesises unnamed parameters for it, and
   reading those reported the typedef's named parameter as missing until 2026-10-16. */
#include <stddef.h>
#include <stdint.h>

typedef void (*callback_t)(int32_t value);
typedef void handler_t(int32_t value);
typedef int32_t (*no_arguments_t)(void);

struct operations
{
    int32_t (*apply)(int32_t left, int32_t right);
    void    (*table[2])(int32_t value, int32_t count);
};

static handler_t      handle;
static no_arguments_t g_none;

static void handle(int32_t value)
{
    (void)value;
}

static void register_callback(void (*cb)(int32_t value));
static void register_callback(void (*cb)(int32_t value))
{
    cb(1);
}

static int32_t (*select_operation(int32_t key))(int32_t value);
static int32_t (*select_operation(int32_t key))(int32_t value)
{
    (void)key;

    return NULL;
}

static int32_t use_named(void);
static int32_t use_named(void)
{
    void (*local)(int32_t value) = &handle;

    register_callback(local);
    (void)select_operation(1);
    (void)g_none;

    return 0;
}
