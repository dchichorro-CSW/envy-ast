/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_unreachable_code.c
* Description: Compliant case for MISRA C:2025 Rule 2.1 (R051).
********************************************************************************
*/

/* R051 compliant: every statement has a path to it.

   The last case is the arrangement this chapter's rationale singles out — a default
   clause that guards against a value the enumeration does not name. It is defensive
   code, and it must not be reported as unreachable. */
enum Light
{
    LIGHT_RED,
    LIGHT_AMBER,
    LIGHT_GREEN
};

static int handle_error(void);              //@ R207
static int handle_error(void)               //@ R207
{
    return -1;
}

static int next_light(enum Light current);  //@ R207
static int next_light(enum Light current)   //@ R207
{
    int result = 0;                         //@ R207

    switch (current)
    {
        case LIGHT_RED:
            result = 1;
            break;

        case LIGHT_AMBER:
            result = 2;
            break;

        case LIGHT_GREEN:
            result = 3;
            break;

        default:
            result = handle_error();
            break;
    }

    return result;
}

static int early_return(int value);         //@ R207 R207
static int early_return(int value)          //@ R207 R207
{
    int result = value;                     //@ R207

    if (value < 0)
    {
        result = 0;
    }
    else
    {
        result = value + 1;
    }

    return result;
}
