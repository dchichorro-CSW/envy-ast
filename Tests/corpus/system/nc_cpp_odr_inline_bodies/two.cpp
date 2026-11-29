#include "two.hpp"

namespace corpus
{
    std::int32_t use_two()
    {
        const Meter meter{ 2 };

        return meter.scaled() + clamp_low(-1) + detail::offset(1);
    }
} // namespace corpus
