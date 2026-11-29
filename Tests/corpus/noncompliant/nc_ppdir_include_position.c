/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ppdir_include_position.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.1 (R135).
********************************************************************************
*/

/* R135 non-compliant: an #include preceded by something other than a comment or
   another preprocessing directive. Including a header part-way through a file can
   be undefined — using part of the library before the header that declares it, or
   including in the middle of a declaration — and it hides what the file depends
   on from anyone reading the top of it. */
#include <stddef.h>

typedef struct Node
{
    size_t length;
} Node;

#include <limits.h>   //@ R135

static int capacity(void);                  //@ R207
static int capacity(void)                   //@ R207
{
    return CHAR_BIT;
}
