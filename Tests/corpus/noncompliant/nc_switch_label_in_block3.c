/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_label_in_block3.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.2 (R009).
********************************************************************************
*/

/* R009 non-compliant: a case label declared inside a nested block. */
static int pick3(int x);                    //@ R207 R207
static int pick3(int x)                     //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 10: r = 1; break;
        case 20: r = 2; break;
        {
            case 30: r = 3; break; //@ R009
        }
        default: r = 0; break;
    }
    return r;
}
