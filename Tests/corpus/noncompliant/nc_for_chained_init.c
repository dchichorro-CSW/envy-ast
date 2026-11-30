/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_chained_init.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.4 (R119).
********************************************************************************
*/

/* R119 non-compliant: a chained assignment in the first clause (t = i = 0). The
   value of 'i = 0' is used as the value assigned to 't', which is what Rule 13.4
   forbids. The outer 't = ...' is the whole clause, so its own value is discarded
   and it raises nothing.

   It must NOT raise R028: the counter is still initialised in the first clause,
   advanced only by the update clause and tested by the condition, so the for loop
   itself is well-formed. This fixture is why an early version dropped the first clause -- a
   naive collector saw only the outer target of a chain and took the loop for one that
   never initialises its counter -- and since the first clause came back on 2026-10-17
   it reads every assignment of the chain. */
static int weighted_total(const int *w, int nCol); //@ R207 R207 R207
static int weighted_total(const int *w, int nCol) //@ R207 R207 R207
{
    int t;                                  //@ R207
    int i;                                  //@ R207
    for (t = i = 0; i < nCol; i++)   //@ R119
    {
        t = t + w[i];
    }
    return t;
}
