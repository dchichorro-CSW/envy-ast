/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_generic_semantics.c
* Description: Non-compliant C case: generic semantics.
********************************************************************************
*/

/* Chapter 23 semantic defects.

   R195: the controlling expression is never evaluated, only its type taken, so a
         side effect written there simply does not happen. R194 is expected on the
         same line and always will be: a side effect can only appear in a
         controlling expression that is *not* a macro argument, and that is itself
         the 23.1 defect. The two rules overlap by construction — 23.1 is Advisory
         and 23.2 Required, so a project that deviates from the first still wants
         the second.
   R198: a generic selection matches exactly and applies no conversion, so a
         pointer that would convert implicitly in any other context falls silently
         through to the default.
   R199: a comparison has essentially Boolean type but standard type int, so the
         association chosen is not the one the essential type model implies. */
#define PROBE_SIZE() _Generic(next_value(), int: 1, default: 0)
#define PICK_POINTER(p) _Generic((p), int *: 1, default: 0)
#define PICK_VALUE(x) _Generic((x), int: 1, default: 0)

static int next_value(void);                //@ R207

static int measure(void);                   //@ R207
static int measure(void)                    //@ R207
{
    return PROBE_SIZE();   //@ R194 R195
}

static int route(const int *reading);       //@ R207 R207
static int route(const int *reading)        //@ R207 R207
{
    /* 'const int *' does not match 'int *' exactly, so this reaches the default. */
    return PICK_POINTER(reading);   //@ R198
}

static int decide(int a, int b);            //@ R207 R207 R207
static int decide(int a, int b)             //@ R207 R207 R207
{
    return PICK_VALUE(a > b);   //@ R199
}
