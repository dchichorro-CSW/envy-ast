/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ptr_to_bool.c
* Description: Compliant case for MISRA C:2025 Rule 11.11 (R113).
********************************************************************************
*/

/* R113 (11.11) compliant: a pointer tested against null explicitly, and the Boolean that
   comparison yields passed, stored and returned instead of the pointer. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static bool flag(bool value);
static bool flag(bool value)
{
    return value;
}

static bool present(const int32_t* object);
static bool present(const int32_t* object)
{
    return object != NULL;
}

static bool explicit_tests(const int32_t* object, const void* generic);
static bool explicit_tests(const int32_t* object, const void* generic)
{
    bool from_object  = (object != NULL);
    bool from_generic = (generic != NULL);
    bool cast_compare = ( bool )(object != NULL);

    return flag(object != NULL) && from_object && from_generic && cast_compare &&
           present(object);
}
