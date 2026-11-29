/* R008 compliant (Rule 16.1): an ordinary label written after a case label, inside the
   clause, labels a statement of that clause's statement list, which the grammar allows. */
#include <stdint.h>

static void use32(uint32_t x);
static void use32(uint32_t x)
{
    (void)x;
}

static void select_value(uint32_t x, uint32_t c);
static void select_value(uint32_t x, uint32_t c)
{
    switch (x)
    {
        case 1U:
            if (c != 0U)
            {
                goto skip;           //@ R002
            }
            use32(1U);
        skip:
            use32(2U);
            break;
        default:
            break;
    }
}
