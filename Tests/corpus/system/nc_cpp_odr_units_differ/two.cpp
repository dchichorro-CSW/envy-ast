#define CORPUS_WIDE_COUNT
#include "wide.hpp"
#include "shared.hpp"

namespace corpus
{
    std::int32_t use_two()
    {
        const Tally tally{ 5, 6 };
        const Grade grade{};
        const Gauge gauge{ 7 };

        pass_on(8); //@ R352

        return static_cast<std::int32_t>(tally.total) + tally.steps + gauge.scaled() +
               busy_code() + scaled_by(2) + made_local(3) + local_size() +
               static_cast<std::int32_t>(grade.level) + ((label()[0] == 'm') ? 1 : 0) +
               static_cast<std::int32_t>(Mode::idle);
    }
} // namespace corpus
