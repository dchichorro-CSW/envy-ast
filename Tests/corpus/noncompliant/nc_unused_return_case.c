/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unused_return_case.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.7 (R020).
********************************************************************************
*/

/* R020 non-compliant: a non-void return value discarded inside a switch case
   (its parent is the case label, not a compound statement). */
static int calc(int x);                     //@ R207 R207
static void run(int x);                     //@ R207
static void run(int x)                      //@ R207
{
    switch (x)
    {
        case 1:
            calc(x);   //@ R020
            break;
        default:
            break;
    }
}
