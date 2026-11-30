/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pointer_origin_retargeted.c
* Description: Compliant case for MISRA C:2025 Rules 18.2, 18.3 and 21.18 (R123, R124, R165).
********************************************************************************
*/

/* R123, R124 and R165 (18.2, 18.3, 21.18) compliant: a pointer whose initializer no
   longer says where it points. Each was given one array when it was declared and then
   something else -- assigned, retargeted through its address, or held where another
   call or another function may have changed it -- so where it points by the time it is
   subtracted, ordered or copied through cannot be told from its declaration, and
   nothing is claimed. Until 2026-10-16 the initializer was read as the answer whatever
   followed it, and every one of these was reported. */
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static int32_t  g_first[4];
static int32_t  g_second[4];
static int32_t* g_cursor = g_first;

static void retarget(int32_t** slot);
static void retarget(int32_t** slot)
{
    *slot = g_second;
}

static void move_cursor(void);
static void move_cursor(void)
{
    g_cursor = g_second;
}

/* Assigned after its declaration: it addresses the second array when it is used. */
static ptrdiff_t reassigned(void);
static ptrdiff_t reassigned(void)
{
    int32_t  first[4]  = { 0 };
    int32_t  second[4] = { 0 };
    int32_t* p         = first;

    p = second;
    p[0] = first[0];

    return p - second;
}

/* Its address handed to a function, which may point it anywhere. */
static int32_t retargeted_by_callee(void);
static int32_t retargeted_by_callee(void)
{
    int32_t  local[4] = { 0 };
    int32_t* p        = local;

    retarget(&p);
    p[0] = local[0];

    return (p < g_second) ? 1 : 0;
}

/* A file-scope pointer another function moves; no reading of this one body can say
   where it points. */
static ptrdiff_t global_pointer(void);
static ptrdiff_t global_pointer(void)
{
    return g_cursor - g_second;
}

/* A static local keeps the value the previous call left in it. */
static int32_t static_local(void);
static int32_t static_local(void)
{
    static int32_t* kept   = g_first;
    const int32_t   result = (kept < g_second) ? 1 : 0;

    kept = g_second;

    return result;
}

/* The copy goes through a pointer that was moved to the larger array before it was
   used, so the length is measured against the wrong object if the initializer is
   believed. */
static void copy_after_retarget(const int32_t* source);
static void copy_after_retarget(const int32_t* source)
{
    int32_t  small[4]  = { 0 };
    int32_t  large[16] = { 0 };
    int32_t* target    = small;

    target = large;
    (void)memcpy(target, source, 32U);
    small[0] = large[0];
}

/* Its address handed to a function, which moves it to the larger array. */
static void retarget_large(int32_t** slot, int32_t* large);
static void retarget_large(int32_t** slot, int32_t* large)
{
    *slot = large;
}

static void copy_after_callee(const int32_t* source);
static void copy_after_callee(const int32_t* source)
{
    int32_t  small[4]  = { 0 };
    int32_t  large[16] = { 0 };
    int32_t* target    = small;

    retarget_large(&target, large);
    (void)memcpy(target, source, 32U);
    small[0] = large[0];
}

/* Moved on one path only: which array it addresses depends on the run. */
static void fill_after_branch(int32_t count);
static void fill_after_branch(int32_t count)
{
    int32_t  small[4]  = { 0 };
    int32_t  large[16] = { 0 };
    int32_t* target    = small;

    if (count > 4)
    {
        target = large;
    }
    (void)memset(target, 0, 32U);
    small[0] = large[0];
}

static int32_t origin_retargeted(const int32_t* source);
static int32_t origin_retargeted(const int32_t* source)
{
    move_cursor();
    copy_after_retarget(source);
    copy_after_callee(source);
    fill_after_branch(source[0]);

    return (int32_t)reassigned() + retargeted_by_callee() + (int32_t)global_pointer() +
           static_local();
}
