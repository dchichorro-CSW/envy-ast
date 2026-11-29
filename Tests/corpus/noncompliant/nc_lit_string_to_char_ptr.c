/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_lit_string_to_char_ptr.c
* Description: Non-compliant case for MISRA C:2025 Rule 7.4 (R079).
********************************************************************************
*/

/* R079 non-compliant: string literals given to objects that can modify them, which
   Rule 7.4 forbids — writing through such a pointer is undefined, and dropping the
   qualifier is what makes the write possible in the first place. */
static char* g_label;

static void set_label(void);
static void set_label(void)
{
    g_label = "name";               //@ R079
}

static char* borrow_text(void);
static char* borrow_text(void)
{
    char* text = "immutable";       //@ R079

    return text;
}
