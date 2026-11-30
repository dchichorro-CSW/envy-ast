/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unreachable_code.c
* Description: Non-compliant case for MISRA C:2025 Rule 2.1 (R051).
********************************************************************************
*/

/* R051 non-compliant: code no path through the function reaches. It cannot affect
   what the program produces, so its presence says the logic is not what was intended
   — and a compiler that does not remove it spends target memory on it.

   The other markers are the shapes that come with making a statement unreachable:
   a return that is no longer the last statement of its function (15.5), a write to
   a parameter (17.8), and the goto that carries control past the dead line (15.1). */
static int after_return(int value);         //@ R207 R207
static int after_return(int value)   //@ R207 R207
{
    return value;

    value = 0; //@ R051 R021
}

static int after_break(int limit);          //@ R207 R207
static int after_break(int limit)           //@ R207 R207
{
    int total = 0;                          //@ R207
    int index = 0;                          //@ R207

    for (index = 0; index < limit; index++)
    {
        total = total + index;
        break;

        total = total + 1; //@ R051
    }

    return total;
}

static int after_goto(int value);           //@ R207 R207
static int after_goto(int value)            //@ R207 R207
{
    int result = value;                     //@ R207

    goto done;   //@ R002

    result = 0; //@ R051

done:
    return result;
}
