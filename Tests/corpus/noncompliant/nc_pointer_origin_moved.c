/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pointer_origin_moved.c
* Description: Non-compliant case for MISRA C:2025 Rules 18.2 and 18.3 (R123, R124).
********************************************************************************
*/

/* R123 and R124 (18.2, 18.3) non-compliant: pointers whose origin is still written down.
   Incrementing a pointer, or adding to it, moves it along the object it addresses
   without changing which object that is, so a pointer given one array and then advanced
   is still in that array when it is subtracted from or ordered against another. A
   pointer that is itself const-qualified keeps its initializer for good, at file scope as
   anywhere else, and a pointer initialised from another pointer is followed through
   both declarations. */
#include <stddef.h>
#include <stdint.h>

static int32_t        g_first[4];
static int32_t        g_second[4];
static int32_t* const g_fixed = g_first;

static ptrdiff_t advanced(void);
static ptrdiff_t advanced(void)
{
    int32_t        first[4]  = { 0 };
    int32_t        second[4] = { 0 };
    const int32_t* p         = first;

    p++;
    first[1] = second[0];

    return p - second;                       //@ R123
}

static int32_t added_to(void);
static int32_t added_to(void)
{
    int32_t        first[8]  = { 0 };
    int32_t        second[8] = { 0 };
    const int32_t* p         = first;

    p += 2;                                  //@ R125
    first[2] = second[0];

    return (p < second) ? 1 : 0;             //@ R124
}

static ptrdiff_t fixed_pointer(void);
static ptrdiff_t fixed_pointer(void)
{
    return g_fixed - g_second;               //@ R123
}

static int32_t through_two_pointers(void);
static int32_t through_two_pointers(void)
{
    int32_t        first[4]  = { 0 };
    int32_t        second[4] = { 0 };
    const int32_t* start     = &first[1];
    const int32_t* next      = start + 1;   //@ R125

    first[0] = second[0];

    return (next >= &second[0]) ? 1 : 0;     //@ R124
}

static int32_t moved_pointers(void);
static int32_t moved_pointers(void)
{
    return (int32_t)advanced() + added_to() + (int32_t)fixed_pointer() +
           through_two_pointers();
}
