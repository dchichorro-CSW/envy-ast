#ifndef CORPUS_ENUM_USED_B_HPP
#define CORPUS_ENUM_USED_B_HPP

#include <cstdint>

namespace corpus
{
    enum class Mode : std::int32_t
    {
        Off,
        On
    };

    bool is_on(Mode mode);
}

#endif
