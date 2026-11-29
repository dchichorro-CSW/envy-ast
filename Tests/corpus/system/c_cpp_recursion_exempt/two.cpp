#include "exempt.hpp"

namespace corpus
{
    std::int32_t outer(std::int32_t v)
    {
        static_assert(fold_even(4) == 1, "evaluated during translation");
        return inner(v) + widen(static_cast<std::int16_t>(v));
    }
} // namespace corpus
