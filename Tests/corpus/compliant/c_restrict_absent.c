/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_restrict_absent.c
* Description: Compliant case for MISRA C:2025 Rule 8.14 (R031).
********************************************************************************
*/

/* R031 (8.14) compliant: no restrict written anywhere in the project's code. Calling a
   library function whose parameters the library declares restrict is not a use, and
   neither is any other qualifier in the positions the rule now looks at. */
#include <stdint.h>
#include <string.h>

typedef const int32_t* view_t;

struct pair
{
    const int32_t*    first;
    volatile int32_t* second;
};

static void copy(int32_t destination[4], const int32_t source[4]);
static void copy(int32_t destination[4], const int32_t source[4])
{
    (void)memcpy(destination, source, 4U * sizeof( int32_t ));
}

static uint32_t named_types(const int32_t* source);
static uint32_t named_types(const int32_t* source)
{
    const int32_t* cast    = ( const int32_t* ) source;
    uint32_t       size    = ( uint32_t ) sizeof( const int32_t* );
    view_t         literal = ( ( view_t[1] ){ source } )[0];

    return size + ((cast == literal) ? 1U : 0U);
}
