/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: unit.cpp
* Description: Source file of the whole-program case c_cpp_unused_function.
********************************************************************************
*/

/* R307 (0.2.4) compliant: every function whose visibility is limited is reached
   in one of the four ways the standard accepts — called from a member, called
   from a friend, address taken, or named in an unevaluated operand. */
#include "header.hpp"

namespace corpus
{
    namespace
    {
        std::int32_t measured() // used — its address is taken below
        {
            return 4;
        }

        std::int32_t sized() // used — named in an unevaluated operand
        {
            return 5;
        }
    } // namespace

    using Handler = std::int32_t (*)();

    std::int32_t Probe::published() const
    {
        return scaled();
    }

    std::int32_t Probe::scaled() const
    {
        return 1;
    }

    std::int32_t Probe::befriended() const
    {
        return 2;
    }

    std::int32_t peek(const Probe& probe)
    {
        return probe.befriended();
    }

    std::int32_t drive(const Probe& probe)
    {
        const Handler      handler = &measured;
        const std::int32_t width   = static_cast<std::int32_t>(sizeof(sized()));

        return probe.published() + peek(probe) + handler() + width;
    }
} // namespace corpus
