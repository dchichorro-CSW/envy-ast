/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_language_extensions.c
* Description: Non-compliant case for MISRA C:2025 Dir 1.2 (R202).
********************************************************************************
*/

/* R202 (Dir 1.2) — constructs the compiler provides that the C Standard does not.

   Knowing which toolchain is in use is not what this needs: an extension is visible in the
   tree as itself. Five forms are reported — a vendor attribute, a statement expression, a
   call to a compiler builtin, a case label covering a range, and an array of no elements.

   Reported where the extension is **written**, so one kept behind a macro — which is what
   the directive advises — collapses to a single finding at the macro rather than one per
   use. The last function here shows that: three uses, one finding. */

#include <stdint.h>

static uint8_t s_buffer[16] __attribute__((aligned(4)));    //@ R202

struct Packed
{
    uint8_t  tag;
    uint32_t value;
} __attribute__((packed));                                  //@ R202

static int32_t s_empty[0];                                  //@ R202

static int32_t twice(int32_t value);
static int32_t twice(int32_t value)
{
    return ({ int32_t doubled = value * 2; doubled; });      //@ R202
}

static int32_t likely_positive(int32_t value);
static int32_t likely_positive(int32_t value)
{
    /* Rule 10.3 has a word about the arguments too: __builtin_expect declares long
       parameters, so a truth value and an unsuffixed constant both change essential
       type category on the way in. There is no compliant spelling -- casting FROM a
       Boolean is what Rule 10.5 forbids -- which is one more reason the builtin is
       what this file is about. */
    return (int32_t)__builtin_expect(value > 0, 1);          //@ R098 R202
}

static int32_t classify(int32_t value);
static int32_t classify(int32_t value)
{
    int32_t result = 0;

    switch (value)
    {
        case 1 ... 5:                                        //@ R202
            result = 1;
            break;

        default:
            result = 0;
            break;
    }

    return result;
}

/* Kept behind a macro, which is the arrangement the directive asks for — so the
   dependency is reported once, at the one place it lives. */
#define SECTIONED __attribute__((section(".special")))       //@ R202

static uint8_t s_first SECTIONED;
static uint8_t s_second SECTIONED;
static uint8_t s_third SECTIONED;
