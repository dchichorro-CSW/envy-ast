/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_label_deep.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.2 (R009).
********************************************************************************
*/

/* R009 non-compliant: a case label sits inside a nested block. */
static int route(int x);                    //@ R207 R207
static int route(int x)                     //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        default: r = 9; break;
        {
            case 5:  r = 5; break; //@ R009
        }
        case 6:  r = 6; break;
    }
    return r;
}
