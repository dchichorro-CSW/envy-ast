/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_escaping_address_beside_truth_value.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) non-compliant: the address of a local returned or stored as an address --
   as a pointer to its type, to void and to const, as an array that decays, in a static
   pointer, in the caller's pointer through a parameter and in a pointer of an enclosing
   block -- each beside the same address converted to a truth value, which hands on no
   address and carries only Rule 11.11's finding (R127 reported each of those until
   then). */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static int32_t* g_kept;
static bool     g_flag;

static int32_t* returned_as_a_pointer(void);
static int32_t* returned_as_a_pointer(void)
{
    int32_t value = 0;

    return &value; //@ R127
}

static bool returned_as_a_truth_value(void);
static bool returned_as_a_truth_value(void)
{
    int32_t value = 0;

    return &value; //@ R113
}

static void* returned_as_a_pointer_to_void(void);
static void* returned_as_a_pointer_to_void(void)
{
    int32_t value = 0;

    return &value; //@ R127
}

static const int32_t* array_returned_as_a_pointer(void);
static const int32_t* array_returned_as_a_pointer(void)
{
    int32_t values[2] = { 0, 0 };

    return values; //@ R127
}

static bool array_returned_as_a_truth_value(void);
static bool array_returned_as_a_truth_value(void)
{
    int32_t values[2] = { 0, 0 };

    return values; //@ R113
}

static void stored_in_statics(void);
static void stored_in_statics(void)
{
    int32_t value = 0;

    g_kept = &value; //@ R127
    g_flag = &value; //@ R113
}

static void stored_in_the_callers(int32_t** out, bool* flag);
static void stored_in_the_callers(int32_t** out, bool* flag)
{
    int32_t value = 0;

    *out  = &value; //@ R127
    *flag = &value; //@ R113
}

static int32_t stored_in_an_enclosing_block(void);
static int32_t stored_in_an_enclosing_block(void)
{
    const int32_t* kept = NULL;
    bool           seen = false;

    {
        int32_t value = 0;

        kept = &value; //@ R127
        seen = &value; //@ R113
    }

    return (seen && (kept != NULL)) ? 1 : 0;
}
