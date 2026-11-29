/* R112 compliant: the atomic qualifier used as the language intends.
 *
 * A pointer to void is fine; it is the *atomic void* that the guideline forbids,
 * and the two are easy to confuse when reading the rule quickly. */
#include <stdint.h>

static _Atomic int32_t counter;
static _Atomic uint8_t flag;
static void* _Atomic   atomic_pointer_to_void;

static void atomic_touch(void)
{
    counter                = 1;
    flag                   = 0U;
    atomic_pointer_to_void = &counter;
}

static void (*const atomic_entry)(void) = &atomic_touch;
