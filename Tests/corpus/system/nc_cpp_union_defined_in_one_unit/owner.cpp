#include "handle.hpp"

namespace corpus
{
    union Handle //@ R407
    {
        std::int32_t integer;
        float        real;
    };

    std::int32_t handle_read(const union Handle* value)
    {
        return value->integer;
    }
} // namespace corpus
