#include "shared.hpp"

#include <cstdint>

namespace corpus_shared
{
    std::int32_t second()
    {
        return shared_helper() + first();
    }
}
