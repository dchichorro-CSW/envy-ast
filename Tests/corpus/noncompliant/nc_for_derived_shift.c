/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_derived_shift.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 non-compliant: the update clause advances a derived value — a running
   mask shifted left each pass (mask <<= 1) — that the loop condition never
   tests. Only 'bit' is the loop counter; the derived mask belongs in the body.
   Mirrors the doubling idiom seen on real code (Lua 'ttlg *= 2'). */
static int count_matching_bits(unsigned value); //@ R207 R207
static int count_matching_bits(unsigned value) //@ R207 R207
{
    int      bit;                           //@ R207
    unsigned mask;                          //@ R207
    int      count = 0;                     //@ R207
    for (bit = 0, mask = 1U; bit < 32; bit++, mask <<= 1)   //@ R028 R045 R045 R118
    {
        if ((value & mask) != 0U)
        {
            count = count + 1;
        }
    }
    return count;
}
