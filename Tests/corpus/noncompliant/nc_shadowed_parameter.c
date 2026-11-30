/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_shadowed_parameter.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.3 (R065).
********************************************************************************
*/

/* R065 (5.3) non-compliant: a parameter of a function definition hiding an identifier
   declared at file scope. C gives a parameter the scope of the function's body, so
   inside it the file-scope name cannot be reached -- the standard's own example of the
   rule is this shape. Until 2026-10-17 a parameter was never compared at all. */
#include <stdint.h>

struct sample
{
    int32_t value;
};

static int32_t g_level = 0;
enum channel { CHANNEL_A, CHANNEL_B };

static int32_t read_sample(const struct sample *s);
static int32_t read_sample(const struct sample *s)
{
    return s->value;
}

static int32_t scaled(const struct sample *g_level);
static int32_t scaled(const struct sample *g_level)       //@ R065
{
    return read_sample(g_level);
}

static int32_t selected(int32_t CHANNEL_B);
static int32_t selected(int32_t CHANNEL_B)                //@ R065
{
    return CHANNEL_B + 1;
}

static int32_t named(int32_t read_sample);
static int32_t named(int32_t read_sample)                 //@ R065
{
    return read_sample * 2;
}
