/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_use_after_destroy.c
* Description: Compliant case for MISRA C:2025 Rule 22.15 (R188).
********************************************************************************
*/

/* R188 (22.15) compliant: nothing reaches an object after it was destroyed.

   The third function is the shape that has to stay silent — creating the object afresh is
   what makes its storage live again, so 'mtx_destroy' followed by 'mtx_init' is how such
   an object is reused rather than a use of the destroyed one. */

#include <stddef.h>
#include <stdint.h>
#include <threads.h>

static mtx_t s_lock;
static mtx_t s_reused;
static cnd_t s_ready;
static tss_t s_slot;
static mtx_t s_spare;

static void set_up(void);
static void set_up(void)
{
    (void)mtx_init(&s_lock, mtx_plain);
    (void)mtx_init(&s_reused, mtx_plain);
    (void)cnd_init(&s_ready);
    (void)tss_create(&s_slot, NULL);
}

static void use_then_destroy(void);
static void use_then_destroy(void)
{
    (void)mtx_lock(&s_lock);
    (void)cnd_wait(&s_ready, &s_lock);
    (void)mtx_unlock(&s_lock);

    (void)cnd_destroy(&s_ready);
    (void)mtx_destroy(&s_lock);
}

static void destroy_several(void* value);
static void destroy_several(void* value)
{
    (void)tss_set(s_slot, value);
    (void)tss_delete(s_slot);
}

static void destroy_and_recreate(void);
static void destroy_and_recreate(void)
{
    (void)mtx_destroy(&s_reused);
    (void)mtx_init(&s_reused, mtx_plain);

    (void)mtx_lock(&s_reused);
    (void)mtx_unlock(&s_reused);
}

/* The marks are forgotten at a label, a case or a default and after a jump, and sizeof does
   not evaluate its operand: nothing here reaches the mutex after destroying it. The review
   of 2026-10-16 found the shapes reported. */
static void set_up_spare(void);
static void set_up_spare(void)
{
    (void)mtx_init(&s_spare, mtx_plain);
}

static int32_t destroyed_on_one_path(int32_t keep);
static int32_t destroyed_on_one_path(int32_t keep)
{
    int32_t result = 0;

    if (keep != 0)
    {
        goto in_use;                        //@ R002
    }

    (void)mtx_destroy(&s_spare);
    return 0;

in_use:
    result = 1;
    (void)mtx_lock(&s_spare);
    (void)mtx_unlock(&s_spare);

    return result;
}

static int32_t destroyed_in_one_case(int32_t which);
static int32_t destroyed_in_one_case(int32_t which)
{
    int32_t result = 0;

    switch (which)
    {
    case 0:
        result = 1;
        (void)mtx_destroy(&s_spare);
        break;
    default:
        result = 2;
        (void)mtx_lock(&s_spare);
        (void)mtx_unlock(&s_spare);
        break;
    }

    return result;
}

static size_t size_after_destroying(void);
static size_t size_after_destroying(void)
{
    (void)mtx_destroy(&s_spare);

    return sizeof(s_spare);
}
