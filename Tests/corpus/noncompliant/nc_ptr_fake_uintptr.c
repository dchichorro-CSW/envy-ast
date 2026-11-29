/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ptr_fake_uintptr.c
* Description: Non-compliant case for MISRA C:2025 Rules 11.4 and 11.6 (R107, R109).
********************************************************************************
*/

/* R107 (11.4) and R109 (11.6) non-compliant: a type NAMED uintptr_t or intptr_t that
   cannot hold a pointer. The exception is for the types the Standard provides so that a
   pointer survives the round trip; a project that declares its own 32-bit uintptr_t on
   a 64-bit target has the name without the property, and its conversions lose the top
   half of the address. Freestanding, so the project's own fixed-width names -- which in a
   C11 unit are the library's (Rule 5.10). Dir 4.6 does not ask about them: they are
   <stdint.h>'s names, the vehicle it asks for, though two state no width in figures
   (reported as such until the review of 2026-10-17). */
typedef signed int   int32_t;   //@ R072
typedef unsigned int uintptr_t;   //@ R072
typedef signed int   intptr_t;   //@ R072

static void truncate_addresses(const int32_t* object, const void* generic);
static void truncate_addresses(const int32_t* object, const void* generic)
{
    uintptr_t first  = ( uintptr_t ) object;        //@ R107
    intptr_t  second = ( intptr_t ) object;         //@ R107
    uintptr_t third  = ( uintptr_t ) generic;       //@ R109
    const int32_t* back = ( const int32_t* ) first; //@ R107

    (void)second;
    (void)third;
    (void)back;
}
