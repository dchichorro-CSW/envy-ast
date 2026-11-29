#include "b.hpp"

namespace corpus
{
    std::int32_t reads()
    {
        // sized() returns char, which the addition promotes to int — the
        // numeric value of a character, which Rule 7.0.3 refuses.
        return static_cast<std::int32_t>(width) + sized('a');   //@ R349
    }
} // namespace corpus
