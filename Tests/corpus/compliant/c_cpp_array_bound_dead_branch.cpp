/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_array_bound_dead_branch.cpp
* Description: Compliant case for MISRA C++:2023 Rule 8.7.1 (R372).
********************************************************************************
*/

// R372 (C++ 8.7.1) compliant: a constant index guarded by a condition that is constant
// in each instantiation of a template. 'if ( N > 5 )' is taken where the array has six
// elements or more and the index is inside it; where the array is smaller the branch is
// never evaluated, so no pointer is formed and nothing is outside anything. A member
// array and a local one, an arm of the conditional operator and an else branch are all
// the same case. Until 2026-10-16 the line was reported from the instantiation in which
// it is dead -- for a local array since that rule was first built, and for a member
// array since member bounds were read.
//
// The R300 markers are Rule 0.0.1's reading of the same instantiations: in each, one
// branch of every such if is unreachable, and R300 judges each instantiation as a
// function of its own. Whether it should is an open question, and the markers are to go
// if that is settled the other way.
#include <cstddef>
#include <cstdint>

namespace corpus
{
    template<std::int32_t N>
    struct Small
    {
        std::uint8_t data[N];

        std::uint8_t tail() const
        {
            if (N > 5)
            {
                return data[5]; //@ R300
            }

            return data[0]; //@ R300
        }

        std::uint8_t pick() const
        {
            return (N > 2) ? data[2] : data[0];
        }
    };

    template<std::int32_t N>
    std::uint8_t local_tail()
    {
        std::uint8_t bytes[N] = {}; //@ R399

        if (N < 4)
        {
            return bytes[0]; //@ R300
        }
        else
        {
            return bytes[3]; //@ R300
        }
    }

    std::uint8_t use_them()
    {
        const Small<2> small{};
        const Small<8> large{};

        // Summed as uint32_t, so that Rule 7.0.5 has no promotion to report.
        return static_cast<std::uint8_t>(
            static_cast<std::uint32_t>(small.tail()) + static_cast<std::uint32_t>(large.tail()) +
            static_cast<std::uint32_t>(small.pick()) + static_cast<std::uint32_t>(large.pick()) +
            static_cast<std::uint32_t>(local_tail<2>()) +
            static_cast<std::uint32_t>(local_tail<6>()));
    }
} // namespace corpus
