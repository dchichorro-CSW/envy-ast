/*
 * R397 compliant — exercises the header so that everything in it is really compiled.
 */
#include "c_cpp_unnamed_namespace_alternatives.hpp"

#include <cstdint>

namespace corpus_alternatives
{
    std::int32_t total()
    {
        Counter counter;

        return doubled(counter.next()) + largest(std::int32_t{ 1 }, std::int32_t{ 2 });
    }
}
