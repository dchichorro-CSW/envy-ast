/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_thread_reuse_relock.c
* Description: Non-compliant case for MISRA C:2025 Rules 22.11 and 22.18 (R184, R191).
********************************************************************************
*/

/* R184 (22.11) and R191 (22.18).

   R184: a thread joined or detached a second time. Either call disposes of the thread,
   so doing it twice is undefined. The first case is the standard's own example.
   R191: a non-recursive mutex locked by a thread that already holds it. A mutex created
   with mtx_recursive is exempt, which is what makes the second lock of s_recursive
   below compliant.
   R190 (22.17) rides along on the pair of unlocks that follows the double lock: a
   non-recursive mutex is held at most once, so the second unlock releases one this
   thread no longer holds. */

#include <stddef.h>
#include <stdint.h>
#include <threads.h>

static thrd_t s_first;
static thrd_t s_second;
static mtx_t  s_plain;
static mtx_t  s_recursive;

static int run(void* ignore);               //@ R207
static int run(void* ignore)                //@ R207
{
    (void)ignore;
    return 0;
}

static void set_up(void);
static void set_up(void)
{
    (void)mtx_init(&s_plain, mtx_plain);
    /* The C11 mutex flags are constants of an ANONYMOUS enumeration, so each is
       essentially signed (Appendix D.6.2.2) -- and Rule 10.1 gives a bitwise operator
       only essentially unsigned operands. Combining them is what the library asks for,
       so the operands are made unsigned for the combination and the result converted
       back to the type mtx_init declares. */
    (void)mtx_init(&s_recursive,
                   (int)((uint32_t)mtx_plain | (uint32_t)mtx_recursive));
    (void)thrd_create(&s_first, &run, NULL);
    (void)thrd_create(&s_second, &run, NULL);
}

static void dispose_twice(void);
static void dispose_twice(void)
{
    (void)thrd_join(s_first, NULL);
    (void)thrd_join(s_first, NULL);         //@ R184

    (void)thrd_detach(s_second);
    (void)thrd_detach(s_second);            //@ R184
}

static void lock_twice(void);
static void lock_twice(void)
{
    (void)mtx_lock(&s_plain);
    (void)mtx_lock(&s_plain);               //@ R191
    (void)mtx_unlock(&s_plain);
    (void)mtx_unlock(&s_plain);             //@ R190

    /* A recursive mutex may be locked again by the thread that holds it. */
    (void)mtx_lock(&s_recursive);
    (void)mtx_lock(&s_recursive);
    (void)mtx_unlock(&s_recursive);
    (void)mtx_unlock(&s_recursive);
}
