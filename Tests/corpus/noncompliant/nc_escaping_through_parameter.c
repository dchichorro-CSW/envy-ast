/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_escaping_through_parameter.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) non-compliant: the address of a local stored in the caller's object,
   through a pointer parameter the function never retargets. Whatever the caller passed
   existed before this call began, so it outlives every object the call declares -- a
   parameter as much as a local -- and once the function returns the stored address is
   indeterminate. The three spellings of a write through a pointer are all the same
   store. */
#include <stdint.h>

struct sink
{
    int32_t* slot;
    int32_t* slots[2];
};

static void through_dereference(int32_t** out);
static void through_dereference(int32_t** out)
{
    int32_t value = 0;

    *out = &value;                           //@ R127
}

static void through_member(struct sink* target);
static void through_member(struct sink* target)
{
    int32_t value = 0;

    target->slot = &value;                   //@ R127
    target->slots[1] = &value;               //@ R127
}

static void through_element(int32_t** table);
static void through_element(int32_t** table)
{
    int32_t buffer[4] = { 0 };

    table[1] = buffer;                       //@ R127
}

static void parameter_address(int32_t** out, int32_t value);
static void parameter_address(int32_t** out, int32_t value)
{
    *out = &value;                           //@ R127
}

/* Moving the parameter along the caller's array leaves it in the caller's object. */
static void after_increment(int32_t** table);
static void after_increment(int32_t** table)
{
    int32_t value = 0;

    table++;                                 //@ R021
    *table = &value;                         //@ R127
}
