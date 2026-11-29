/* R042 compliant: main is the rule's own exception — the environment calls it, so
   there is no interface for a declaration to keep in step with. */
#include <stddef.h>

int main(int argc, char** argv)
{
    /* The value returned is assigned to main's own int, which Rule 10.3 covers, so
       the truth value is converted deliberately rather than by the language. */
    return ((argc > 1) && (argv[1] != NULL)) ? 1 : 0;
}
