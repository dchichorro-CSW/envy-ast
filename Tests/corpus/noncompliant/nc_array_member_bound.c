/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_array_member_bound.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.1 (R122).
********************************************************************************
*/

/* R122 (18.1) non-compliant: a constant index or offset outside an array MEMBER, and
   outside a single object. Each member of a structure is an object in its own right, so
   an index past a member's last element is outside its array however much of the
   structure follows it. Selected with '.' from a declared object, a member's bound is
   exactly its storage; reached through a pointer, it is too, unless it is the trailing
   one- or zero-element array a C90 flexible member was written as. An object that is
   not an array is an array of one element as far as pointer arithmetic goes, so two
   past it is outside, and so is reading the element one past it. */
#include <stdint.h>

struct samples
{
    int32_t values[10];
    int32_t count;
};

struct nested
{
    struct
    {
        int32_t pair[2];
    } inner;
    int32_t tail;
};

struct framed
{
    int32_t length;
    uint8_t body[4];
};

static struct samples g_samples;
static struct samples g_series[3];

static int32_t declared_objects(void);
static int32_t declared_objects(void)
{
    struct samples s      = { { 0 }, 0 };
    struct nested  n      = { { { 0, 0 } }, 0 };
    int32_t        result = 0;
    const int32_t* p      = &s.values[11];   //@ R122

    result += s.values[10];                  //@ R122
    result += g_samples.values[12];          //@ R122
    result += g_series[1].values[10];        //@ R122
    result += n.inner.pair[2];               //@ R122
    result += s.values[-1];                  //@ R122
    p = s.values + 11;                       //@ R122 R125

    return result + *p;
}

static int32_t through_pointers(const struct samples* sp, const struct framed* fp);
static int32_t through_pointers(const struct samples* sp, const struct framed* fp)
{
    int32_t result = 0;

    result += sp->values[10];                //@ R122
    result += (int32_t)fp->body[6];          //@ R122
    result += (*sp).values[11];              //@ R122

    return result;
}

static int32_t single_objects(int32_t param);
static int32_t single_objects(int32_t param)
{
    int32_t        level  = 0;
    int32_t        result = 0;
    const int32_t* p      = &level + 2;     //@ R122 R125

    result += (&level)[1];                   //@ R122
    result += (&level)[2];                   //@ R122
    p = &param + 2;                          //@ R122 R125

    return result + *p;
}
