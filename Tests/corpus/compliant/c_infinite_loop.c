/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_infinite_loop.c
* Description: Compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 compliant: for(;;) has no controlling expression, so 14.3 does not apply
   (it is the MISRA-clean deliberate infinite loop). */
static int poll(int n);                     //@ R207 R207
static int poll(int n)                      //@ R207 R207
{
    int i = 0;                              //@ R207
    for (;;)
    {
        i = i + 1;
        if (i >= n)
        {
            break;
        }
    }
    return i;
}
