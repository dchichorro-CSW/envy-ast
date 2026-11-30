/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ptr_vla.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.8 (R129).
********************************************************************************
*/

/* R129 non-compliant: declares arrays whose size is not a constant expression, which
   Rule 18.8 forbids — the storage such a declaration needs cannot be established
   before the program runs, and a size that turns out to be zero or negative is
   undefined with nothing to report it. */
static int sum_scratch(int count);          //@ R207 R207
static int sum_scratch(int count)           //@ R207 R207
{
    int scratch[count];      //@ R129 R207
    int index = 0;                          //@ R207
    int total = 0;                          //@ R207

    for (index = 0; index < count; index = index + 1)
    {
        scratch[index] = index;
        total          = total + scratch[index];
    }

    return total;
}

static int first_of(int rows, int table[rows]);   //@ R129 R207 R207
static int first_of(int rows, int table[rows])   //@ R129 R057 R086 R207 R207
{
    return table[0];
}
