#include "aliases.hpp"

namespace corpus
{
    Count tally = 0; //@ R340

    std::int32_t scale = 1; //@ R345 R340

    void take(Index given) //@ R345
    {
        static_cast<void>(given);
    }

    Index measured(Count const given) //@ R345 R345
    {
        return given;
    }
} // namespace corpus
