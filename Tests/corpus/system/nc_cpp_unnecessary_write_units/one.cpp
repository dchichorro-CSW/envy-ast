#include "shared.hpp"

namespace corpus
{
    std::int32_t use_one(bool choose)
    {
        return pick<std::int32_t>(1, 2, choose) + refreshed(3);
    }
} // namespace corpus
