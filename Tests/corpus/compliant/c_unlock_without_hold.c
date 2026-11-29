/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_unlock_without_hold.c
* Description: Compliant case for MISRA C:2025 Rule 22.17 (R190).
********************************************************************************
*/

/* R190 (22.17) compliant: every unlock this block can see follows a lock of the same
   mutex, and every wait names one the block holds.

   The last two functions are the shapes that make "this body never locks it" unusable as
   a test. A helper releasing a lock its caller took is legitimate — Rule 22.16's own note
   calls same-function pairing good practice rather than an obligation — and a recursive
   mutex can be held several times over, so an unlock of one says nothing about whether
   the thread still holds it. */

#include <stddef.h>
#include <stdint.h>
#include <threads.h>

static mtx_t s_lock;
static mtx_t s_recursive;
static cnd_t s_ready;

static void set_up(void);
static void set_up(void)
{
    (void)mtx_init(&s_lock, mtx_plain);
    /* The C11 mutex flags are constants of an ANONYMOUS enumeration, so each is
       essentially signed (Appendix D.6.2.2) -- and Rule 10.1 gives a bitwise operator
       only essentially unsigned operands. Combining them is what the library asks for,
       so the operands are made unsigned for the combination and the result converted
       back to the type mtx_init declares. */
    (void)mtx_init(&s_recursive,
                   (int)((uint32_t)mtx_plain | (uint32_t)mtx_recursive));
    (void)cnd_init(&s_ready);
}

static void lock_and_release(void);
static void lock_and_release(void)
{
    (void)mtx_lock(&s_lock);
    (void)mtx_unlock(&s_lock);

    /* Locked again before it is released again. */
    (void)mtx_lock(&s_lock);
    (void)mtx_unlock(&s_lock);
}

static void wait_while_holding(void);
static void wait_while_holding(void)
{
    (void)mtx_lock(&s_lock);
    (void)cnd_wait(&s_ready, &s_lock);

    /* The wait reacquired the mutex before returning, so this releases one that is held. */
    (void)mtx_unlock(&s_lock);
}

static void release_the_callers_lock(void);
static void release_the_callers_lock(void)
{
    (void)mtx_unlock(&s_lock);
}

static void unlock_a_recursive_mutex_twice(void);
static void unlock_a_recursive_mutex_twice(void)
{
    (void)mtx_lock(&s_recursive);
    (void)mtx_lock(&s_recursive);
    (void)mtx_unlock(&s_recursive);
    (void)mtx_unlock(&s_recursive);
}

/* The scan forgets what it holds at a label, a case or a default and after a jump: a cleanup
   a goto reaches holding the lock, and another case of a switch, are not what follows the
   unlock above them. The review of 2026-10-16 found the shape reported. */
static int32_t released_in_the_cleanup(int32_t failed);
static int32_t released_in_the_cleanup(int32_t failed)
{
    int32_t result = 0;

    (void)mtx_lock(&s_lock);

    if (failed != 0)
    {
        goto cleanup;                       //@ R002
    }

    (void)mtx_unlock(&s_lock);
    return 0;

cleanup:
    result = 1;
    (void)mtx_unlock(&s_lock);

    return result;
}

static int32_t released_in_either_case(int32_t which);
static int32_t released_in_either_case(int32_t which)
{
    int32_t step = 0;

    (void)mtx_lock(&s_lock);

    switch (which)
    {
    case 0:
        step = 1;
        (void)mtx_unlock(&s_lock);
        break;
    case 1:
        step = 2;
        (void)mtx_unlock(&s_lock);
        break;
    default:
        step = 3;
        (void)mtx_unlock(&s_lock);
        break;
    }

    return step;
}

static int32_t released_by_default(int32_t which);
static int32_t released_by_default(int32_t which)
{
    int32_t step = 0;

    (void)mtx_lock(&s_lock);

    switch (which)
    {
    case 0:
        step = 1;
        (void)mtx_unlock(&s_lock);
        break;
    default:
        step = 2;
        (void)mtx_unlock(&s_lock);
        break;
    }

    return step;
}
