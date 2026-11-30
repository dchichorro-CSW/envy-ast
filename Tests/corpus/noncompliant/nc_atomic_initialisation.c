/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_atomic_initialisation.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.7 (R095).
********************************************************************************
*/

/* R095 non-compliant: an atomic object with automatic storage duration accessed before
   anything initialises it. Such an object is not simply one of its underlying type —
   the implementation may keep a lock or other state alongside the value — so accessing
   one before that state exists is undefined.

   The amplification permits two forms of initialisation for an automatic atomic: an
   initialiser in the declaration, or a call to atomic_init. Neither is present here. */

#include <stdatomic.h>

static int read_before_init(void);          //@ R207
static int read_before_init(void)           //@ R207
{
    _Atomic int counter;

    return counter;                     //@ R095
}

static void write_before_init(int value);   //@ R207
static void write_before_init(int value)    //@ R207
{
    _Atomic int slot;

    slot = value;                       //@ R095
}

static int exchange_before_init(int value); //@ R207 R207
static int exchange_before_init(int value)  //@ R207 R207
{
    _Atomic int cell;

    return atomic_exchange(&cell, value);   //@ R095
}
