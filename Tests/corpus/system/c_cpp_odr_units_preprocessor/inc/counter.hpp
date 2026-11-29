/* Uses the preprocessor's counter once, so that the unit including this header
   first counts one more by the time it reaches shared.hpp than the other unit. */
#ifndef MIND_THE_AST_C_CPP_ODR_UNITS_PREPROCESSOR_COUNTER_H
#define MIND_THE_AST_C_CPP_ODR_UNITS_PREPROCESSOR_COUNTER_H

#include <cstdint>

namespace corpus
{
    constexpr std::int32_t first_slot = __COUNTER__;
} // namespace corpus

#endif /* MIND_THE_AST_C_CPP_ODR_UNITS_PREPROCESSOR_COUNTER_H */
