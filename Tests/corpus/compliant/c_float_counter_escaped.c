/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_float_counter_escaped.c
* Description: Compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 compliant (Rule 14.1): a floating member or element that something the loop calls
   can change, or that stops being one object. The array, the structure or the pointer it is
   reached through leaves the loop -- passed on, or its address taken -- after which nothing
   here can say the object moves the same way on every iteration; and a member reached
   through a pointer the loop moves, or an element whose index the loop changes, is another
   object on each iteration. Until 2026-10-17 only the counter's own address was asked
   about, and every one of these was reported. */
#include <stdint.h>

typedef float float32_t;

typedef struct
{
    float32_t level;
    float32_t rate;
} gauge_t;

typedef struct node
{
    float32_t    weight;
    struct node *next;
} node_t;

static void reset_all(float32_t values[2]);
static void reset_all(float32_t values[2])
{
    values[1] = 0.0f;
}

static void reset_gauge(gauge_t *g);
static void reset_gauge(gauge_t *g)
{
    g->level = 0.0f;
}

static float32_t array_passed_on(void);
static float32_t array_passed_on(void)
{
    float32_t arr[2] = { 0.0f, 0.0f };

    while (arr[1] < 1.0f)
    {
        arr[1] += 0.25f;
        reset_all(arr);
    }

    return arr[1];
}

static void pointer_passed_on(gauge_t *g);
static void pointer_passed_on(gauge_t *g)
{
    while (g->level < 1.0f)
    {
        g->level += 0.25f;
        reset_gauge(g);
    }
}

static float32_t structure_address_taken(void);
static float32_t structure_address_taken(void)
{
    gauge_t s = { 0.0f, 0.0f };

    while (s.level < 1.0f)
    {
        s.level += 0.25f;
        reset_gauge(&s);
    }

    return s.level;
}

static void pointer_moves(node_t *p);
static void pointer_moves(node_t *p)
{
    node_t *at = p;

    while (at->weight < 1.0f)
    {
        at->weight += 0.25f;
        at = at->next;
    }
}

static void index_moves(float32_t buf[8]);
static void index_moves(float32_t buf[8])
{
    uint32_t i = 0U;

    while (buf[i] < 1.0f)
    {
        buf[i] += 0.25f;
        i++;
    }
}
