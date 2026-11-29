/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ptr_nesting.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.5 (R126).
********************************************************************************
*/

/* R126 non-compliant: more than two pointer declarators applied consecutively to a
   type, which Rule 18.5 advises against — past that point it is very hard to keep
   straight what the declaration means and which level an expression dereferences.
   The typedef counts as the type it stands for, so nesting cannot be hidden. */
typedef int* IntPointer;

static int*** g_deep;                       //@ R126 R207

static int*** deepest(int*** value);   //@ R126 R126 R207 R207
static int*** deepest(int*** value)         //@ R126 R126 R207 R207
{
    return value;
}

struct Registry
{
    char*** names;                   //@ R126
};

static void store(IntPointer** slot);   //@ R126
static void store(IntPointer** slot)        //@ R126
{
    *slot = 0;   //@ R111
}
