#include "handle.hpp"

namespace corpus
{
    std::int32_t handle_use(const union Handle* value)
    {
        const union Handle* copy  = value;
        const Handle*       plain = copy;

        return (plain != nullptr) ? handle_read(plain) : 0;
    }
} // namespace corpus
