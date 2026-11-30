/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ptr_conversions.c
* Description: Compliant C case: pointer conversions.
********************************************************************************
*/

/* Chapter 11 compliant: a pointer converted only to a pointer to a character type,
   which the Standard permits so that an object's bytes may be read; a qualifier added
   rather than dropped; a function pointer converted only to a compatible one; and null
   written as the standard macro and compared explicitly. */
#include <stddef.h>

typedef void (*Simple)(void);

static void handler(void);

static char* as_bytes(int* values);         //@ R207
static char* as_bytes(int* values)          //@ R207
{
    return (char*)values;
}

static const int* read_only(int* values);   //@ R207 R207
static const int* read_only(int* values)    //@ R207 R207
{
    values[0] = 0;

    return values;
}

static Simple entry_point(void);
static Simple entry_point(void)
{
    return &handler;
}

static int first_or_zero(const int* values); //@ R207 R207
static int first_or_zero(const int* values) //@ R207 R207
{
    const int* cursor = NULL;               //@ R207
    int        result = 0;                  //@ R207

    if (values != NULL)
    {
        cursor = values;
    }

    if (cursor != NULL)
    {
        result = *cursor;
    }

    return result;
}
