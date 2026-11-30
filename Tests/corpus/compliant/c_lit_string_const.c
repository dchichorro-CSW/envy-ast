/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_lit_string_const.c
* Description: Compliant case for MISRA C:2025 Rule 7.4 (R079).
********************************************************************************
*/

/* R079 compliant: a string literal reaches a pointer to const-qualified char, or
   initialises an array of its own, which is what Rule 7.4 asks for — neither can be
   used to modify the literal. */
static const char* g_label = "name";

static const char* borrow_text(void);
static const char* borrow_text(void)
{
    const char* text = "immutable";

    return text;
}

static unsigned long copy_length(void);     //@ R207
static unsigned long copy_length(void)      //@ R207
{
    char buffer[8] = "abc";

    return (unsigned long)buffer[0];
}
