/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ptr_uintptr_chain.c
* Description: Compliant case for MISRA C:2025 Rules 11.4 and 11.6 (R107, R109).
********************************************************************************
*/

/* R107 (11.4) and R109 (11.6) compliant: a pointer held in intptr_t or uintptr_t,
   which both rules except, whichever name the program gives that type. A project's
   `typedef uintptr_t address_t;` IS uintptr_t -- C says so -- and the exception is
   looked for along the typedef chain, not only at its outer name. Until 2026-10-16 only
   the outer name counted, so the same conversion was compliant or not by spelling. */
#include <stdint.h>

typedef uintptr_t address_t;
typedef address_t register_address_t;
typedef intptr_t  offset_t;

static void addresses(const int32_t* object, const void* generic);
static void addresses(const int32_t* object, const void* generic)
{
    address_t          first  = ( address_t ) object;
    register_address_t second = ( register_address_t ) object;
    offset_t           third  = ( offset_t ) generic;
    const uintptr_t    fourth = ( const uintptr_t ) generic;
    const int32_t*     back   = ( const int32_t* ) first;
    const void*        again  = ( const void* ) third;

    (void)second;
    (void)fourth;
    (void)back;
    (void)again;
}
