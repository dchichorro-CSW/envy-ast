/* The second copy, written apart from the first: no unit includes both, which would
   not compile, so only the whole program sees the pair. Each body differs. */
#ifndef MIND_THE_AST_NC_CPP_ODR_INLINE_BODIES_TWO_H
#define MIND_THE_AST_NC_CPP_ODR_INLINE_BODIES_TWO_H

#include <cstdint>

namespace corpus
{
    struct Meter                                //@ R332
    {
        std::int32_t value;

        std::int32_t scaled() const             //@ R330 R332
        {
            return value * 3;
        }
    };

    inline std::int32_t clamp_low(std::int32_t given) //@ R330 R332
    {
        return (given < 1) ? 1 : given;
    }

    namespace detail
    {
        inline std::int32_t offset(std::int32_t given) //@ R330 R332
        {
            return given - 1;
        }
    } // namespace detail

    std::int32_t use_one();
    std::int32_t use_two();
} // namespace corpus

#endif /* MIND_THE_AST_NC_CPP_ODR_INLINE_BODIES_TWO_H */
