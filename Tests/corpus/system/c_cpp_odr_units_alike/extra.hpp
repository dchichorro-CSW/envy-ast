/* Declarations only one unit of this group reads before shared.hpp. Nothing in
   shared.hpp names them, so they change none of its definitions. */
#ifndef MIND_THE_AST_C_CPP_ODR_UNITS_ALIKE_EXTRA_H
#define MIND_THE_AST_C_CPP_ODR_UNITS_ALIKE_EXTRA_H

#include <cstdint>

namespace corpus
{
    void record_extra(std::int64_t value);
} // namespace corpus

#endif /* MIND_THE_AST_C_CPP_ODR_UNITS_ALIKE_EXTRA_H */
