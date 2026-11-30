/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_main_loop_c90.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

//@std c90
/* R018 non-compliant (Rule 17.4): a C90 main whose last statement is a loop that can end
   reaches the end of its body without a value. */
extern int work(void);               //@ R088 R207

int main(void)                       //@ R018
{
    while (work() != 0)
    {
    }
}
