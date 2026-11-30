/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stdlib_user_free.c
* Description: Compliant case for MISRA C:2025 Rule 21.3 (R150).
********************************************************************************
*/

#include <stddef.h>

/* R150 compliant: a project's own pool functions that reuse the Standard Library
   names are not the library functions Rule 21.3 forbids — the rule is about the
   library's dynamic allocation, not about every identifier with that spelling.
   Rule 5.10 flags these declarations, which is why this fixture is not in
   compliant/: reusing a file-scope identifier the Standard's library clause defines
   is forbidden outright — the standard's own example is declaring memcpy by hand.
   The two rules are both right and say different things: chapter 21 asks whether
   the *library* function is being used (it is not), and chapter 5 asks whether a
   reserved *name* is being declared (it is). */
typedef struct
{
    unsigned char bytes[64];                //@ R207
    unsigned int  used;                     //@ R207
} Pool;

static void free(Pool* pool)   //@ R072
{
    pool->used = 0U;
}

static unsigned char* malloc(Pool* pool, unsigned int bytes)   //@ R072 R207 R207
{
    unsigned char* block = NULL;            //@ R207

    if ((pool->used + bytes) <= 64U)
    {
        block      = &pool->bytes[pool->used];
        pool->used = pool->used + bytes;
    }

    return block;
}

static unsigned char* reserve(Pool* pool, unsigned int bytes); //@ R207 R207
static unsigned char* reserve(Pool* pool, unsigned int bytes) //@ R207 R207
{
    unsigned char* block = malloc(pool, bytes); //@ R207

    free(pool);

    return block;
}
