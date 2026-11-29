/* R136 / R137 compliant: the header is named directly, in the form the language
   defines, with forward slashes and no comment-opening sequence. */
#include <stddef.h>

static size_t element_size(void);
static size_t element_size(void)
{
    return sizeof(int);
}
