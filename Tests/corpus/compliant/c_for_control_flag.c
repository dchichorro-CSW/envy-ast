/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_control_flag.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 compliant: a loop-control flag is set in the body to end the loop early;
   the counter itself is touched only by the for clauses. Modifying a control
   flag in the body — not the counter — keeps the loop well-formed. */
static int find_value(const int *a, int n, int key); //@ R207 R207 R207 R207
static int find_value(const int *a, int n, int key) //@ R207 R207 R207 R207
{
    int i;                                  //@ R207
    int found = 0;                          //@ R207
    for (i = 0; (i < n) && (found == 0); i++)
    {
        if (a[i] == key)
        {
            found = 1;
        }
    }
    return found;
}
