/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_shadowed_identifier.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.3 (R065).
********************************************************************************
*/

/* R065 non-compliant: an identifier declared in an inner scope hiding one already
   visible from an outer scope. A reference that looks like it names the outer
   identifier silently names the inner one, so a reader has to know the whole scope
   structure to tell which is meant. */
static int total;                           //@ R207

static int accumulate(const int *values, int count); //@ R207 R207 R207
static int accumulate(const int *values, int count) //@ R207 R207 R207
{
    int total = 0;   //@ R065 R207
    int index = 0;                          //@ R207

    for (index = 0; index < count; index++)
    {
        int count = values[index];   //@ R065 R207

        total = total + count;
    }

    return total;
}

static int nested(int outer);               //@ R207 R207
static int nested(int outer)                //@ R207 R207
{
    int result = outer;                     //@ R207

    {
        int outer = 2;   //@ R065 R207

        result = result + outer;
    }

    return result;
}

/* A typedef name shares the ordinary name space, so it hides an object just as an
   object would. */
typedef int Handle;   //@ R207

static int reuse(void);                     //@ R207
static int reuse(void)                      //@ R207
{
    int Handle = 1;   //@ R065 R207

    return Handle;
}
