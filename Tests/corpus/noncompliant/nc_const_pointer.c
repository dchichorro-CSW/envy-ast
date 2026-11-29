/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_const_pointer.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.13 (R086).
********************************************************************************
*/

/* R086 non-compliant: a pointer that nothing writes through, and that is never
   copied into a pointer which could, so it should address a const-qualified type.

   The finding is at the definition rather than at the prototype: only there is every
   use of a parameter visible, and only there can the question be answered. */
#include <stddef.h>

static int read_only(int* values, size_t count); //@ R207 R207
static int read_only(int* values, size_t count) //@ R086 R207 R207
{
    size_t index = 0U;
    int    total = 0;                       //@ R207

    for (index = 0U; index < count; index++)
    {
        total = total + values[index];
    }

    return total;
}

struct Frame
{
    int width;                              //@ R207
    int height;                             //@ R207
};

static int area_of(struct Frame* frame);    //@ R207
static int area_of(struct Frame* frame) //@ R086 R207
{
    return frame->width * frame->height;
}

/* A local pointer that only ever reads. The parameter it copies from is *not*
   reported: handing an address to a pointer that could write through it is exactly
   what the amplification says leaves the qualifier off. */
static int first_of(int* source, size_t count); //@ R207 R207
static int first_of(int* source, size_t count) //@ R207 R207
{
    int* cursor = source; //@ R086 R207

    return (count > 0U) ? *cursor : 0;
}
