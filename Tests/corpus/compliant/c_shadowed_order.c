/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_shadowed_order.c
* Description: Compliant case for MISRA C:2025 Rule 5.3 (R065).
********************************************************************************
*/

/* R065 (5.3) compliant: an inner name hides an outer one only once the outer one has
   been declared. A local, and a parameter, named like a file-scope name declared
   further down the file hide nothing -- until 2026-10-17 the local was reported. (The
   later names are a typedef and an enumeration constant, which have no linkage, so
   that Rules 5.8 and 5.9 have nothing to say either.) A parameter of a function type
   has a scope that ends with its declarator, and hides nothing a body could reach. And
   the tag and the ordinary name spaces are separate: a tag hides no object, and an
   object no tag. A tag only used in a block names the outer type and declares nothing. */
#include <stddef.h>
#include <stdint.h>

struct shape
{
    int32_t sides;
};

typedef int32_t (*measure_t)(const struct shape *shape);

static int32_t early(int32_t late_level);
static int32_t early(int32_t late_level)
{
    const int32_t late_count = late_level;

    return late_count;
}

static int32_t sides_of(const struct shape *s);
static int32_t sides_of(const struct shape *s)
{
    return s->sides;
}

static int32_t names(void);
static int32_t names(void)
{
    const int32_t       shape  = 3;
    const struct shape *outer  = NULL;
    const measure_t     method = &sides_of;
    struct counted
    {
        int32_t late_level;
    } c = { 1 };

    return shape + c.late_level + ((outer == NULL) ? 0 : method(outer));
}

typedef int32_t late_count;
enum { late_level = 2 };

static late_count after(void);
static late_count after(void)
{
    return late_level + early(late_level) + names();
}
