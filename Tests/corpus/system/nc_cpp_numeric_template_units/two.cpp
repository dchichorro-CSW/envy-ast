#include "shared.hpp"

namespace corpus
{
    std::int32_t use_two(std::uint32_t u32, std::uint16_t u16)
    {
        return static_cast<std::int32_t>(narrowed(u32)) + doubled(u16);
    }
} // namespace corpus
