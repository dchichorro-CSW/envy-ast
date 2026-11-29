#include "defs.hpp"

namespace corpus
{
    void declared_only()
    {
    }

    std::int32_t use_them()
    {
        declared_only();
        implemented_inline();

        Gauge gauge{ limit };
        gauge.reset();

        return gauge.doubled();
    }
} // namespace corpus
