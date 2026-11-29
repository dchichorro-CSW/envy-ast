/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_used_label_and_params.c
* Description: Compliant case for MISRA C:2025 Rules 2.6 and 2.7 (R056, R057).
********************************************************************************
*/

/* R056 / R057 compliant: every parameter is read, and the function declares no
   label at all.

   A switch's case and default labels are part of the switch statement rather than
   label declarations, so Rule 2.6 does not reach them however the switch is
   written — that is what this fixture locks in. (The must-not-flag case for a label
   that *is* jumped to lives in nc_unused_label.c, where the goto it needs is
   already expected.) */
static int classify(int value, int limit);  //@ R207 R207 R207
static int classify(int value, int limit)   //@ R207 R207 R207
{
    int result = 0;                         //@ R207

    switch (value)
    {
        case 0:
        {
            result = 0;
            break;
        }
        default:
        {
            result = (value > limit) ? 1 : -1;
            break;
        }
    }

    return result;
}

static int accumulate(const int *values, int count, int seed); //@ R207 R207 R207 R207
static int accumulate(const int *values, int count, int seed) //@ R207 R207 R207 R207
{
    int index = 0;                          //@ R207
    int total = seed;                       //@ R207

    for (index = 0; index < count; index++)
    {
        total = total + values[index];
    }

    return total;
}
