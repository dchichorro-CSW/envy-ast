#define CORPUS_WIDE_EXTENT
#include "shared.hpp"

namespace corpus
{
    std::int32_t use_two()
    {
        const Window<std::int32_t> window{ 3, 4 };

        return scaled(window.first) + static_cast<std::int32_t>(window.extent);
    }
} // namespace corpus
