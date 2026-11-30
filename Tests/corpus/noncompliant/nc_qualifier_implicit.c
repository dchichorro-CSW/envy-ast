/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_qualifier_implicit.c
* Description: Non-compliant case for MISRA C:2025 Rule 11.8 (R110).
********************************************************************************
*/

/* R110 (11.8) non-compliant: a qualifier dropped from the type addressed where a value is
   ASSIGNED and no cast is written -- an initialiser, `=`, an argument and a return. C
   accepts each with no more than a warning, and Amendment 4 rewrote the rule from
   "cast" to "conversion"; MISRA's own `s_t *sptr = &astr;` is the implicit form. A
   generic pointer losing its const in an initialiser was already reported; the same
   for an object pointer was not. */
#include <stdint.h>
#include <string.h>

static int32_t* g_target;

static void store(int32_t* destination);
static void store(int32_t* destination)
{
    *destination = 0;
}

static int32_t* writable(const int32_t* source);
static int32_t* writable(const int32_t* source)
{
    return source;                                  //@ R110
}

static void drop_qualifiers(const int32_t* fixed, volatile int32_t* device, const void* generic);
static void drop_qualifiers(const int32_t* fixed, volatile int32_t* device, const void* generic)
{
    int32_t* first = fixed;                         //@ R110
    void*    plain = generic;                       //@ R110

    g_target = device;                              //@ R110
    store(fixed);                                   //@ R110
    store(writable(fixed));
    store(first);
    (void)memset(plain, 0, 4U);
}
