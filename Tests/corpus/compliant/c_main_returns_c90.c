/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_main_returns_c90.c
* Description: Compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

//@std c90
/* R018 compliant (Rule 17.4): a C90 main that returns a value on every path. */
extern int work(void);               //@ R088 R207

int main(void)
{
    if (work() != 0)
    {
        return 1;
    }
    return 0;
}
