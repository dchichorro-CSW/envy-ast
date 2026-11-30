/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ptr_conversions.c
* Description: Non-compliant C case: pointer conversions.
********************************************************************************
*/

/* Chapter 11 non-compliant: pointer conversions the rules forbid — between a function
   pointer and anything else (11.1), to or from a pointer to an incomplete type (11.2),
   between different object types (11.3), between a pointer and an arithmetic type
   (11.4, 11.6), from a generic pointer to an object pointer (11.5), and one that drops
   a qualifier from the type addressed (11.8). */
struct Opaque;

typedef void (*Simple)(void);
typedef int (*Other)(int);                  //@ R034 R207

static void handler(void);

static void* function_as_object(void);
static void* function_as_object(void)
{
    return (void*)&handler;             //@ R104
}

static Other retyped_function(Simple entry);
static Other retyped_function(Simple entry)
{
    return (Other)entry;                //@ R104
}

static int* from_opaque(struct Opaque* handle); //@ R207
static int* from_opaque(struct Opaque* handle) //@ R207
{
    return (int*)handle;                //@ R105
}

static long* widen_element(int* values);    //@ R207 R207
static long* widen_element(int* values)     //@ R207 R207
{
    return (long*)values;               //@ R106
}

static unsigned long address_of(int* values); //@ R207 R207
static unsigned long address_of(int* values)   //@ R086 R207 R207
{
    return (unsigned long)values;       //@ R107
}

static int* at_address(unsigned long address); //@ R207 R207
static int* at_address(unsigned long address) //@ R207 R207
{
    return (int*)address;               //@ R107
}

static int* from_generic(void* block);      //@ R207
static int* from_generic(void* block)       //@ R207
{
    return (int*)block;                 //@ R108
}

static unsigned long generic_address(void* block); //@ R207
static unsigned long generic_address(void* block)   //@ R086 R207
{
    return (unsigned long)block;        //@ R109
}

static int* writable(const int* values);    //@ R207 R207
static int* writable(const int* values)     //@ R207 R207
{
    return (int*)values;                //@ R110
}
