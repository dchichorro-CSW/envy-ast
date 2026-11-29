#include "one.hpp"

namespace corpus
{
    std::int32_t use_one()
    {
        std::int32_t count = 0;

        return counted(&count) + ((origin()[0] == 'c') ? 1 : 0) +
               ((built_for()[0] == 'b') ? 1 : 0);
    }
} // namespace corpus
