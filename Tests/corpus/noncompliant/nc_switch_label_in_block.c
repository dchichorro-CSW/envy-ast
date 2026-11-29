/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_label_in_block.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.2 (R009).
********************************************************************************
*/

/* R009 non-compliant: a case label is nested inside an inner block. */
static int classify_b(int x);               //@ R207 R207
static int classify_b(int x)                //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 0:  r = 1; break;
        {
            case 1:  r = 2; break; //@ R009
        }
        default: r = 9; break;
    }
    return r;
}
