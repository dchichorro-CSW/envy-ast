/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pointer_pair_origin.c
* Description: Non-compliant case for MISRA C:2025 Rules 18.2 and 18.3 (R123, R124).
********************************************************************************
*/

/* R123 (18.2) and R124 (18.3): two pointers that address different objects, subtracted
   or ordered. The difference and the ordering of two unrelated addresses have no defined
   meaning — an implementation may hold the objects in unrelated parts of the address
   space entirely.

   The subtraction cases are the standard's own example, which traces the origins through
   the pointer variables' initialisers. */

typedef long ptrdiff_t;   //@ R072 R207

static ptrdiff_t subtract_across_arrays(void);
static ptrdiff_t subtract_across_arrays(void)
{
    int  a1[10] = { 0 };                    //@ R207
    int  a2[10] = { 0 };                    //@ R207
    const int* p1 = &a1[1];                 //@ R207
    const int* p2 = &a2[9];                 //@ R207

    return p1 - p2;                     //@ R123
}

static ptrdiff_t subtract_the_arrays_themselves(void);
static ptrdiff_t subtract_the_arrays_themselves(void)
{
    int first[4]  = { 0 };                  //@ R207
    int second[4] = { 0 };                  //@ R207

    return &first[0] - &second[0];      //@ R123
}

static int order_across_arrays(void);       //@ R207
static int order_across_arrays(void)        //@ R207
{
    int  a1[10] = { 0 };                    //@ R207
    int  a2[10] = { 0 };                    //@ R207
    const int* p1 = &a1[0];                 //@ R207
    const int* p2 = &a2[0];                 //@ R207

    return (p1 < p2) ? 1 : 0;           //@ R124
}
