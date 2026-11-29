/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_do_while_zero.c
* Description: Non-compliant C case: do while zero.
********************************************************************************
*/

/* do{...}while(0) is exempt from R029 (14.3, the macro idiom) but its '0' is not
   essentially Boolean, so it trips R030 (14.4). The report is at the 'do' keyword. */
static int run_once(int n);                 //@ R207 R207
static int run_once(int n)                  //@ R207 R207
{
    int total = 0;                          //@ R207
    do   //@ R030
    {
        total = total + n;
    } while (0);
    return total;
}
