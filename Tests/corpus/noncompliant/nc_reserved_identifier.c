/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_reserved_identifier.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.10 (R072).
********************************************************************************
*/

/* R072 non-compliant: names the C Standard reserves. An implementation is entitled
   to rely on these meaning what the Standard says and to treat them specially, so
   reusing one makes the program's behaviour undefined with nothing in the source to
   show it.

   Three of the clauses are exact: a name beginning with two underscores, or with an
   underscore followed by an upper-case letter, is reserved anywhere; a name with a
   single leading underscore is reserved at file scope. The fourth is the identifiers
   the Standard's library clause defines — 'free' here — which are reserved at file
   scope too, and redeclaring one by hand is the standard's own example.

   A declaration and its definition are each a declaration, so each is reported. */
#include <stddef.h>

static int __internal_state;   //@ R072 R207
static int _Cache;             //@ R072 R207
static int _tally;             //@ R072 R207

static void free(void *block);   //@ R072
static void free(void *block)    //@ R072 R086
{
    (void)block;
}

typedef struct __Node   //@ R072
{
    int value;                              //@ R207
} __Node;               //@ R072

static int total(void);                     //@ R207
static int total(void)                      //@ R207
{
    free(NULL);

    return __internal_state + _Cache + _tally;
}
