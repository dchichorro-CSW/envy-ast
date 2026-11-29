/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_const_pointer.c
* Description: Compliant case for MISRA C:2025 Rule 8.13 (R086).
********************************************************************************
*/

/* R086 compliant: every pointer either already addresses a const-qualified type, or
   is one the amplification leaves alone — because something writes through it, or
   because it is copied into a pointer that could. */
#include <stddef.h>

static void store(int* target, int value);  //@ R207 R207
static void store(int* target, int value)   //@ R207 R207
{
    /* Written through, so the qualifier cannot apply. */
    *target = value;
}

static int total_of(const int* values, size_t count); //@ R207 R207
static int total_of(const int* values, size_t count) //@ R207 R207
{
    size_t index = 0U;
    int    total = 0;                       //@ R207

    /* Already const-qualified: the rule is satisfied. */
    for (index = 0U; index < count; index++)
    {
        total = total + values[index];
    }

    return total;
}

static void fill(int* buffer, size_t count); //@ R207
static void fill(int* buffer, size_t count) //@ R207
{
    size_t index = 0U;

    /* Copied into a pointer that is not const-qualified, so it may be written
       through somewhere this function cannot see. */
    for (index = 0U; index < count; index++)
    {
        store(&buffer[index], (int)index);
    }
}

static int* handed_back(int* values);       //@ R207 R207
static int* handed_back(int* values)        //@ R207 R207
{
    /* Returned as a pointer that is not const-qualified. */
    return values;
}

/* A parameter of a function whose address is taken cannot be qualified without
   changing the function's type, so it is left alone. */
static int measure(int* values);            //@ R207 R207
static int measure(int* values)             //@ R207 R207
{
    return values[0];
}

typedef int (*Measure)(int* values);        //@ R207

static Measure chosen(void);
static Measure chosen(void)
{
    return &measure;
}
