/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_const_pointer_offsets.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.13 (R086).
********************************************************************************
*/

/* R086 (8.13) non-compliant: pointers only ever read through, at an offset or after
   being moved, which could point at a const-qualified type. Reading '*( p + 1 )' is a
   read; 'p++' on its own moves p and writes nothing; a pointer handed back through a
   return type that points at const could be const; and a value read OUT of the object --
   'p->len' used as an index -- is a copy, which the walk carried on as though it were
   still the object until 2026-10-16. */
#include <stdint.h>

struct record
{
    int32_t len;
    int32_t value;
};

static int32_t read_ahead(int32_t* p)               //@ R086
{
    return *(p + 1);                                //@ R125
}

static void step_only(int32_t* p)                   //@ R086
{
    p++;                                            //@ R021
}

static const int32_t* view_of(int32_t* p)           //@ R086
{
    return p + 1;                                   //@ R125
}

static void index_only(uint8_t* buffer, struct record* r) //@ R086
{
    buffer[r->len] = 0U;
}

static const int32_t* member_view(struct record* r) //@ R086
{
    return &r->value;
}

static void readers(int32_t* values, uint8_t* buffer, struct record* row);
static void readers(int32_t* values, uint8_t* buffer, struct record* row)
{
    (void)read_ahead(values);
    step_only(values);
    (void)view_of(values);
    index_only(buffer, row);
    (void)member_view(row);
}
