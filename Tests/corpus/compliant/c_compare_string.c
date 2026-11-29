/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_compare_string.c
* Description: Compliant case for MISRA C:2025 Rule 21.14 (R161).
********************************************************************************
*/

/* R161 compliant: strings are compared with a string comparison, and the byte
   comparison is kept for what it is for — objects that are not strings. */
#include <string.h>

struct Header
{
    unsigned int tag;                       //@ R207
    unsigned int length;                    //@ R207
};

static int same_string(const char* left, const char* right); //@ R207
static int same_string(const char* left, const char* right) //@ R207
{
    return (strcmp(left, right) == 0) ? 1 : 0;
}

static int same_header(const struct Header* left, const struct Header* right); //@ R207
static int same_header(const struct Header* left, const struct Header* right) //@ R207
{
    return (memcmp(&left->tag, &right->tag, sizeof(left->tag)) == 0) ? 1 : 0;
}
