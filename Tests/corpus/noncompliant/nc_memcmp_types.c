/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_memcmp_types.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.16 (R163).
********************************************************************************
*/

/* R163 non-compliant: memcmp applied to objects that cannot meaningfully be
   compared byte by byte.

   A structure carries padding whose value is unspecified, so two objects whose
   members are all equal can still compare as different. A union may compare equal
   because two different members happen to share a representation. A floating type
   can hold one value in more than one representation. A character array is usually
   a string, and comparing by a byte count rather than by the terminator reads past
   the end of it. */
#include <string.h>

struct Packet
{
    unsigned char kind;                     //@ R207
    unsigned long length;                   //@ R207
};

union Reading   //@ R133
{
    unsigned int range;                     //@ R207
    unsigned int height;                    //@ R207
};

static int same_packet(const struct Packet *a, const struct Packet *b); //@ R207
static int same_packet(const struct Packet *a, const struct Packet *b) //@ R207
{
    return memcmp(a, b, sizeof(struct Packet));   //@ R163
}

static int same_reading(const union Reading *a, const union Reading *b); //@ R207
static int same_reading(const union Reading *a, const union Reading *b) //@ R207
{
    return memcmp(a, b, sizeof(union Reading));   //@ R163
}

static int same_scale(const double *a, const double *b); //@ R207
static int same_scale(const double *a, const double *b) //@ R207
{
    return memcmp(a, b, sizeof(double));   //@ R163
}

static int same_name(const char *a, const char *b); //@ R207
static int same_name(const char *a, const char *b) //@ R207
{
    return memcmp(a, b, 6U);   //@ R163
}
