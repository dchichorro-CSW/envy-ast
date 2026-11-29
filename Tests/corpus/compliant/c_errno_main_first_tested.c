/* R181 (22.8) compliant by the rule's exception: errno is known to be zero at the program's start,
   and the conversion inside main's first branch is still the first call the program makes --
   the test of argc in front of it calls nothing. */

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

int main(int argc, char* argv[])
{
    double  value  = 0.0;
    int32_t result = 0;

    if (argc > 1)
    {
        value = strtod(argv[1], NULL);

        if ((errno == 0) && (value > 0.0))
        {
            result = 1;
        }
    }

    return result;
}
