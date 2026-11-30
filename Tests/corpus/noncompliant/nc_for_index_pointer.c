/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_index_pointer.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 non-compliant: the classic index + pointer walk. The update clause
   advances both the counter 'i' and a pointer 'pv' that the condition never
   tests, so 'pv' is not a loop counter — MISRA wants it advanced in the body
   (or the element reached as v[i]). This is the most common shape on real code. */
static int sum_values(const int *v, int n); //@ R207 R207 R207
static int sum_values(const int *v, int n)  //@ R207 R207 R207
{
    int        i;                           //@ R207
    const int *pv;                          //@ R207
    int        total = 0;                   //@ R207
    for (i = 0, pv = v; i < n; i++, pv++)   //@ R028 R045 R045 R118
    {
        total = total + *pv;
    }
    return total;
}
