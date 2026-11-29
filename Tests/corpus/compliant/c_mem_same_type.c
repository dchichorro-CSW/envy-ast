/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_mem_same_type.c
* Description: Compliant case for MISRA C:2025 Rules 21.15 and 21.16 (R162, R163).
********************************************************************************
*/

/* R162 / R163 compliant: both pointers address the same type, and that type is one
   a byte-by-byte comparison means something for — MISRA's own compliant example is
   a header of essentially unsigned bytes.

   An array argument counts as a pointer to its element type, since that is what it
   decays to at the call, so an array and a pointer to the same element type agree.
   A generic pointer is left alone by both rules: its type has already been erased,
   so there is nothing for them to see. */
#include "c_mem_same_type.h"

#include <string.h>


static int matches_header(const unsigned char *packet);   //@ R207 R207
static int matches_header(const unsigned char *packet)   //@ R207 R207
{
    return memcmp(packet, g_header, 6U);
}

static void copy_words(unsigned int *dst, const unsigned int *src, unsigned long n);   //@ R207 R207 R207
static void copy_words(unsigned int *dst, const unsigned int *src, unsigned long n)   //@ R207 R207 R207
{
    (void)memcpy(dst, src, n * sizeof(unsigned int));
    (void)memmove(dst, src, n * sizeof(unsigned int));
}

/* A qualifier difference does not make two types incompatible. */
static void refresh(unsigned char *dst, const unsigned char *src);   //@ R207 R207
static void refresh(unsigned char *dst, const unsigned char *src)   //@ R207 R207
{
    (void)memcpy(dst, src, 4U);
}

/* Generic pointers: no type information, so neither rule applies. */
static void blit(void *dst, const void *src, unsigned long n);   //@ R207
static void blit(void *dst, const void *src, unsigned long n)   //@ R207
{
    (void)memcpy(dst, src, n);
}

/* Comparing pointers and enumerations is explicitly permitted by 21.16. */
enum Mode
{
    ModeIdle,
    ModeBusy
};

static int same_mode(const enum Mode *a, const enum Mode *b);   //@ R207
static int same_mode(const enum Mode *a, const enum Mode *b)   //@ R207
{
    return memcmp(a, b, sizeof(enum Mode));
}
