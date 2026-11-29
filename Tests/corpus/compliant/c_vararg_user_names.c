/* R015 compliant (Rule 17.1): names that look like the header's but are not its features --
   a member named after the type, a variadic prototype the rule does not reach, and a
   project's own list type. Nothing here includes <stdarg.h>. */
#include <stdint.h>

typedef uint32_t arg_list_t;

struct options_t
{
    uint32_t   va_list_count;
    arg_list_t args;
};

static uint32_t sum(const struct options_t *o);
static uint32_t sum(const struct options_t *o)
{
    return o->va_list_count + o->args;
}
