/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_function_type_in_macro.c
* Description: Compliant case for MISRA C:2025 Rule 8.2 (R034).
********************************************************************************
*/

/* R034 (8.2) compliant: function types written in type names that a project macro
   spells, each in prototype form -- a cast, a sizeof and a compound literal. A type name
   in an expression is asked the prototype facet only; an unnamed parameter there is not
   reported, the user's decision of 2026-10-17 (73.1). */
#include <stddef.h>
#include <stdint.h>

#define AS_HANDLER(x) ((void (*)(int32_t))(x))
#define HANDLER_SIZE (sizeof(void (*)(int32_t)))
#define HANDLER_OF(x) ((void (*)(int32_t)){ (x) })

static void on_event(int32_t value);
static void on_event(int32_t value)
{
    (void)value;
}

static size_t install(void);
static size_t install(void)
{
    void (*first)(int32_t value)  = AS_HANDLER(on_event);
    void (*second)(int32_t value) = HANDLER_OF(on_event);

    first(1);
    second(2);

    return HANDLER_SIZE + HANDLER_SIZE;
}
