/* R159 non-compliant: includes and uses the floating-point environment, which
   Rule 21.12 forbids. */
#include <fenv.h>            //@ R159

static int has_exception(int mask);         //@ R207 R207
static int has_exception(int mask)          //@ R207 R207
{
    return fetestexcept(mask);     //@ R159
}

static void clear_exception(int mask);      //@ R207
static void clear_exception(int mask)       //@ R207
{
    (void)feclearexcept(mask);     //@ R159
}

static int rounding_mode(void);             //@ R207
static int rounding_mode(void)              //@ R207
{
    return fegetround();           //@ R159
}
