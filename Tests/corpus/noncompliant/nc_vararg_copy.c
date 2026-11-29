/* R015 non-compliant: va_copy used with the other variadic facilities. */
#include <stdarg.h> //@ R015
static void relay(int n, ...);              //@ R207
static void relay(int n, ...)               //@ R207
{
    va_list a;          //@ R015
    va_list b;          //@ R015
    va_start(a, n);     //@ R015
    va_copy(b, a);      //@ R015
    va_end(a);          //@ R015
    va_end(b);          //@ R015
}
