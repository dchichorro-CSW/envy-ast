/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ptr_to_bool.c
* Description: Non-compliant case for MISRA C:2025 Rule 11.11 (R113).
********************************************************************************
*/

/* R113 (11.11) non-compliant: a pointer converted to bool, the first of the implicit
   comparisons with null the amplification lists. In C it is the one that leaves a
   conversion behind -- initialising, passing or returning a _Bool from a pointer, or the
   explicit cast MISRA's own example marks, which breaks Rule 11.4 (R107) or Rule 11.6
   (R109) as well. Rule 11.6 is about a CAST, so the implicit conversion of a generic
   pointer is this rule's alone: it was reported as 11.6 until 2026-10-16. */
#include <stdbool.h>
#include <stdint.h>

static bool flag(bool value);
static bool flag(bool value)
{
    return value;
}

static bool present(const int32_t* object);
static bool present(const int32_t* object)
{
    return object;                                  //@ R113
}

static bool tests(const int32_t* object, const void* generic);
static bool tests(const int32_t* object, const void* generic)
{
    bool from_object  = object;                     //@ R113
    bool from_generic = generic;                    //@ R113
    bool cast_object  = ( bool ) object;            //@ R113 R107
    bool cast_generic = ( bool ) generic;           //@ R113 R109

    return flag(object) && from_object && from_generic && cast_object && cast_generic && //@ R113
           present(object);
}
