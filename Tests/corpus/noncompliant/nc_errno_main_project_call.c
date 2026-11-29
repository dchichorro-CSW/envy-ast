/* R181 (22.8) non-compliant: main calls a function of the project before the conversion, so
   errno is no longer known to hold the value the program started with. */

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

static void prepare(void);

int main(int argc, char* argv[])
{
    uint64_t value = 0U;

    prepare();

    value = strtoull((argc > 1) ? argv[1] : "0", NULL, 10); //@ R181

    return ((errno != 0) || (value == 0U)) ? 1 : 0;
}
