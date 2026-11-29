/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unused_label.c
* Description: Non-compliant case for MISRA C:2025 Rule 2.6 (R056).
********************************************************************************
*/

/* R056 non-compliant: a label nothing jumps to. It points at control flow that was
   changed but not finished, and leaves a reader to work out whether the jump was
   removed on purpose or by accident.

   The goto that reaches 'found' is R002's concern and is expected. */
static int search(const int *values, int count, int wanted); //@ R207 R207 R207 R207
static int search(const int *values, int count, int wanted)   //@ R207 R207 R207 R207
{
    int index = 0;                          //@ R207

    for (index = 0; index < count; index++)
    {
        if (values[index] == wanted)
        {
            goto found;   //@ R002
        }
    }

    return -1;

abandoned:   //@ R056
    return -2;   //@ R051

found:
    return index;
}
