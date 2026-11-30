/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_main_return_no_value_c90.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

//@std c90
/* R018 non-compliant (Rule 17.4): a return with no value in a C90 main. C90 permits the
   statement and leaves the value handed to the host undefined; the exception for main
   covers only reaching the end of its body, and only from C99 on. (Clang diagnoses the
   statement in every edition by default, as -Wreturn-mismatch, and the tree keeps it.) */
extern int work(void);               //@ R088 R207

int main(void)                       //@ R018
{
    if (work() != 0)
    {
        return;
    }
    return 0;
}
