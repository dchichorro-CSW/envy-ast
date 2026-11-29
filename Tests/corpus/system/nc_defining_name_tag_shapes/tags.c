/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: tags.c
* Description: Source file of the whole-program case nc_defining_name_tag_shapes.
********************************************************************************
*/

/* R071 (5.9) non-compliant: three tags, each beside a static object of its own unit with
   the same name -- a structure whose tag and object are declared together, musl's
   'static struct builtin_tls { ... } builtin_tls[1];', a union and an enumeration. Each
   tag reuses the name the static object defines with internal linkage, and until
   2026-10-17 passed as the static itself, the same-entity test asking only linkage
   flags a C tag does not set; Rule 5.7 (R069) reports each tag too. And Rule 8.3 (R083)
   must not read a tag and its object as two declarations of one object, which it did
   with all three until the same day. The structure's tag is written nowhere else, which
   is Rule 2.4's (R054), and the union is Rule 19.2's (R133). */
#include <stdint.h>
#include "tags.h"

static struct s_block                       //@ R071 R069 R054
{
    int32_t v;
} s_block[1];

static int32_t s_level = 0;

union s_level                               //@ R071 R069 R133
{
    int32_t  i;
    uint32_t u;
};

static int32_t s_mode = 1;

enum s_mode { MODE_A, MODE_B };             //@ R071 R069

int32_t tags_total(void)
{
    const union s_level level = { 1 };
    const enum s_mode   mode  = MODE_B;

    return s_block[0].v + s_level + s_mode + level.i + (int32_t)mode + (int32_t)MODE_A;
}

int32_t tags_again(void)
{
    return s_block[0].v + s_level + s_mode;
}
