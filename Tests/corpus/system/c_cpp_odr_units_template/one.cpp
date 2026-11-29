#include "shared.hpp"

namespace corpus
{
    std::int32_t use_one()
    {
        const Slot<std::int32_t> slot{ 3 };

        return larger(slot.twice(), slot.as<std::int32_t>());
    }
} // namespace corpus
