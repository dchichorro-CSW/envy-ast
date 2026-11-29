#include "aligned.hpp"
#include "shared.hpp"

namespace corpus
{
    std::int32_t use_two()
    {
        const Record record{ next_index(std::size_t{3U}), widen(4) };

        return static_cast<std::int32_t>(record.length + storage_alignment()) +
               static_cast<std::int32_t>(record.total);
    }
} // namespace corpus
