#include "shared.hpp"

namespace corpus
{
    std::int64_t use_one()
    {
        const Stride stride{ 2 };

        return widen(stride.amount) + step_size() + stretch(stride) + local_bytes();
    }
} // namespace corpus
