/*
 * R397 non-compliant — the marker is in the companion header, on the line where the
 * macro is expanded.
 */
#include "nc_cpp_unnamed_namespace_macro.hpp"

#include <cstdint>

namespace corpus_macro
{
    std::int32_t total()
    {
        return from_macro();
    }
}
