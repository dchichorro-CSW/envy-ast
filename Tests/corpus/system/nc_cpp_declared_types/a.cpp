#include "a.hpp"

namespace corpus
{
    std::int32_t width = 0;   //@ R340

    std::int32_t depth[3] = { 0, 0, 0 };   //@ R340 R399

    std::int32_t measure()
    {
        return width;
    }

    std::int32_t sized(std::int32_t given)
    {
        return given;
    }

    void halt()
    {
    }

    std::int32_t guarded()
    {
        return 0;
    }
} // namespace corpus
