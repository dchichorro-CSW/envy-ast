#include "b.hpp"

namespace corpus
{
    char sized(char given)
    {
        return given;
    }

    std::int32_t reads()
    {
        return measure() + guarded();
    }
} // namespace corpus
