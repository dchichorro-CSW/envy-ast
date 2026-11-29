#define CORPUS_WIDE_STEP
#include "shared.hpp"

namespace corpus
{
    std::int64_t use_two()
    {
        const Stride stride{ 3 };

        return widen(stride.amount) + step_size() + stretch(stride) + local_bytes();
    }
} // namespace corpus
