/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_memory_order_weak.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.25 (R172).
********************************************************************************
*/

/* R172 non-compliant: a memory-synchronisation operation asking for an ordering
   weaker than sequential consistency. Only memory_order_seq_cst is fully defined
   by the Standard; the rest take their meaning from the target's memory model, so
   neither reasoning nor testing carries from one target to another. */
#include <stdatomic.h>

static void publish(atomic_int *slot, int value); //@ R207
static void publish(atomic_int *slot, int value) //@ R207
{
    atomic_store_explicit(slot, value, memory_order_release);   //@ R172
}

static int consume(atomic_int *slot);       //@ R207
static int consume(atomic_int *slot)        //@ R207
{
    return atomic_load_explicit(slot, memory_order_acquire);   //@ R172
}

static int bump(atomic_int *slot);          //@ R207
static int bump(atomic_int *slot)           //@ R207
{
    return atomic_fetch_add_explicit(slot, 1, memory_order_relaxed);   //@ R172
}

static void barrier(void);
static void barrier(void)
{
    atomic_thread_fence(memory_order_acq_rel);   //@ R172
    atomic_signal_fence(memory_order_consume);   //@ R172
}
