/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_array_bound_template.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 8.7.1 (R372).
********************************************************************************
*/

// R372 (C++ 8.7.1) non-compliant: a constant index outside an array of a template, on a
// path the instantiation takes. A branch whose constant condition selects it in this
// instantiation, an index that is outside in every instantiation, and a condition that
// is not a constant at all are each evaluated, and the pointer the subscript forms is
// past the end of the array. The R300 marker is Rule 0.0.1's reading of the one
// instantiation, in which the last return is not reached.
#include <cstddef>
#include <cstdint>

namespace corpus
{
    template<std::int32_t N>
    struct Ring
    {
        std::uint8_t data[N];

        std::uint8_t taken() const
        {
            if (N > 2)
            {
                return data[5]; //@ R372
            }

            return data[0]; //@ R300
        }

        std::uint8_t always() const
        {
            return data[N + 1]; //@ R372
        }

        std::uint8_t runtime(bool late) const
        {
            if (late)
            {
                return data[6]; //@ R372
            }

            return data[0];
        }
    };

    std::uint8_t use_them(bool late)
    {
        const Ring<4> ring{};

        return static_cast<std::uint8_t>(ring.taken() + ring.always() + ring.runtime(late)); //@ R351 R351 R351
    }
} // namespace corpus
