/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_main_if_c90.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

//@std c90
/* R018 non-compliant (Rule 17.4): a C90 main whose last statement is an if with no else. When
   the test fails, control reaches the end of the body with no value to return, which C90
   leaves as undefined for main as for any other function. */
extern int work(void);               //@ R088 R207

int main(void)                       //@ R018
{
    if (work() != 0)
    {
        return 1;
    }
}
