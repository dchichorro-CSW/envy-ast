/*
 * The second unit of the group, so the whole-program phase runs. Its enumeration is
 * scoped and reached by name, which always counted.
 */
#include "b.hpp"

namespace corpus
{
    bool is_on(Mode mode)
    {
        return mode == Mode::On;
    }
}
