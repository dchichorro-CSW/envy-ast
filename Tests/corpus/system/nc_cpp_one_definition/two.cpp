#include "two.hpp"

namespace corpus
{
    // Defined here as well as in one.cpp: not inline, so the two definitions break
    // the one-definition rule outright rather than merely repeating each other.
    std::int32_t helper()   //@ R330 R332
    {
        return 1;
    }

    std::int32_t use_two()
    {
        const Sample taken{ 1, 2 };

        return taken.second + shared + helper();
    }
} // namespace corpus
