// R310 (C++ Rule 4.1.1) compliant: the same choices written with three operands.
#include <cstdint>

namespace corpus
{
std::int32_t pick_full( std::int32_t a, const std::int32_t* p, const std::int32_t* q );
std::int32_t pick_full( std::int32_t a, const std::int32_t* p, const std::int32_t* q )
{
    const std::int32_t  value  = ( a != 0 ) ? a : 5;
    const std::int32_t* chosen = ( p != nullptr ) ? p : q;
    const std::int32_t  last   = ( value > 3 ) ? value : *chosen;

    return value + *chosen + last;
}
} // namespace corpus
