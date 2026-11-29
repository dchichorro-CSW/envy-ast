/* R015 non-compliant: a va_list parameter and a va_arg extraction. */
#include <stdarg.h> //@ R015
static int first_int(va_list ap);   //@ R015 R207
static int first_int(va_list ap)     //@ R015 R207
{
    return va_arg(ap, int);   //@ R015
}
