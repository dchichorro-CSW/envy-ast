/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_main_falls_off_c11.c
* Description: Compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

/* R018 compliant (Rule 17.4): main reaching the end of its body under C11, which the
   exception covers as it covers C99. */
extern void work(void);              //@ R088

int main(void)
{
    work();
}
