/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_param_reads.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1. Parameters only ever read through, at
 * an offset or through a member read out of the object, whose target could be
 * const-qualified. '*( p + 1 )' is a read, and a member value read out of the object is a
 * copy -- the walk once carried on as if it were the object, and stopped at the '+', so
 * these were missed.
 */
#include <cstdint>

namespace corpus
{
struct Settings
{
    float        width;
    float        height;
    std::int32_t count;
};

struct Size
{
    float width;
    float height;
};

std::int32_t read_ahead(std::int32_t* values)           //@ R392
{
    return *(values + 1);
}

Size size_of(Settings* settings)                        //@ R392
{
    Size result = { settings->width, settings->height };

    return result;
}

void index_by(std::int32_t* table, Settings* settings)  //@ R392
{
    table[settings->count] = 0;
}
} // namespace corpus
