/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_elseif_lookup.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.7 (R007).
********************************************************************************
*/

/* R007 non-compliant: an else-if lookup with no terminating else. */
static int weight(int kind);                //@ R207 R207
static int weight(int kind)   //@ R207 R207
{
    if (kind == 1) //@ R007
    {
        return 10;
    }
    else if (kind == 2)
    {
        return 20;
    }
    return 0;
}
