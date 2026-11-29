/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pointer_pair_origin.c
* Description: Compliant case for MISRA C:2025 Rules 18.2 and 18.3 (R123, R124).
********************************************************************************
*/

/* R123/R124 compliant: pointers into one object are subtracted and ordered freely, and
   where an origin cannot be told nothing is claimed — that is the undecidable half of
   both rules, and guessing at it would report correct code.

   Equality and inequality are always defined and are outside 18.3 entirely.

   The fixture declares ptrdiff_t itself, which reuses a name the library declares (Rule
   5.10) and names a basic type without stating its width (Dir 4.6). */

typedef long ptrdiff_t;   //@ R072 R207

static ptrdiff_t within_one_array(void);
static ptrdiff_t within_one_array(void)
{
    int  values[10] = { 0 };                //@ R207
    const int* first = &values[1];          //@ R207
    const int* last  = &values[9];          //@ R207

    return last - first;
}

static int order_within_one_array(void);    //@ R207
static int order_within_one_array(void)     //@ R207
{
    int  values[10] = { 0 };                //@ R207
    const int* p = &values[2];              //@ R207
    const int* q = &values[7];              //@ R207

    return (p < q) ? 1 : 0;
}

static ptrdiff_t through_parameters(const int* p, const int* q); //@ R207 R207
static ptrdiff_t through_parameters(const int* p, const int* q) //@ R207 R207
{
    /* Where both came from cannot be told here, so nothing is claimed. */
    return p - q;
}

static int compare_for_equality(const int* other); //@ R207 R207
static int compare_for_equality(const int* other) //@ R207 R207
{
    int a1[4] = { 0 };                      //@ R207

    /* Equality is always defined, whatever the two address, and 18.3 does not reach
       it — only the ordering operators are in scope. */
    return (&a1[0] == other) ? 1 : 0;
}
