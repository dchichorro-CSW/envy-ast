#include "exempt.hpp"

namespace corpus
{
    std::int32_t widen(std::int32_t v)
    {
        return v;
    }

    std::int32_t widen(std::int16_t v)
    {
        return widen(static_cast<std::int32_t>(v));
    }

    std::int32_t inner(std::int32_t v)
    {
        const auto later = [](std::int32_t w) { return outer(w); };
        static_cast<void>(later);
        return v;
    }
} // namespace corpus
