/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_memory_order_seq_cst.c
* Description: Compliant case for MISRA C:2025 Rule 21.25 (R172).
********************************************************************************
*/

/* R172 compliant: sequential consistency, whether asked for by name or taken from
   the default.

   The plain (non-_explicit) library operations are macros that expand to the
   _explicit form with memory_order_seq_cst supplied by the header itself. The
   programmer wrote no ordering there, so nothing is reported — the same reasoning
   that keeps the assert macro from being read as a use of abort. */
#include <stdatomic.h>

static void publish(atomic_int *slot, int value); //@ R207
static void publish(atomic_int *slot, int value) //@ R207
{
    atomic_store_explicit(slot, value, memory_order_seq_cst);
    atomic_store(slot, value);
}

static int consume(atomic_int *slot);       //@ R207
static int consume(atomic_int *slot)        //@ R207
{
    (void)atomic_load(slot);

    return atomic_load_explicit(slot, memory_order_seq_cst);
}

static void barrier(void);
static void barrier(void)
{
    atomic_thread_fence(memory_order_seq_cst);
}
