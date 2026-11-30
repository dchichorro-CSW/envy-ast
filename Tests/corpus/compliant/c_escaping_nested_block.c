/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_escaping_nested_block.c
* Description: Compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) compliant: addresses kept by objects that end no later than the object
   addressed. Two objects of one block end together, so does a pointer declared in a
   deeper block than the object it holds, and a member of a local structure -- or of an
   element of a local array of them -- is the local's storage. A static structure may hold
   the address of a static object. A block that is only ever left by returning takes the
   function's own objects with it: nothing declared outside it outlives what was declared
   inside. */
#include <stddef.h>
#include <stdint.h>

struct view
{
    const int32_t* first;
};

static struct view g_view;
static int32_t     g_count;

static int32_t same_block(void);
static int32_t same_block(void)
{
    int32_t        result = 0;
    const int32_t* p      = NULL;

    {
        const int32_t* q     = NULL;
        int32_t        local = 2;

        q = &local;
        result = *q;
    }

    p = &result;

    return *p;
}

static int32_t deeper_pointer(void);
static int32_t deeper_pointer(void)
{
    int32_t outer = 3;
    int32_t result = 0;

    {
        const int32_t* q = NULL;

        q = &outer;
        result = *q;
    }

    return result;
}

static int32_t local_structure(void);
static int32_t local_structure(void)
{
    struct view v        = { NULL };
    struct view views[2] = { { NULL }, { NULL } };
    int32_t     value    = 4;

    v.first = &value;
    views[1].first = &value;

    return *v.first + *views[1].first;
}

static void static_structure(void);
static void static_structure(void)
{
    g_view.first = &g_count;
}

static int32_t returning_block(int32_t flag);
static int32_t returning_block(int32_t flag)
{
    const int32_t* p      = NULL;
    int32_t        result = 0;

    if (flag != 0)
    {
        int32_t own = 5;

        p = &own;
        result = *p;
        return result;
    }

    return result;
}
