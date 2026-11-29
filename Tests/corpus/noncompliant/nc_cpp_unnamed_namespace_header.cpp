/*
 * R397 non-compliant — the findings are in the companion header, which is where the
 * markers are. This file only includes it and uses what it declares, so that the
 * header is really compiled rather than merely read.
 */
#include "nc_cpp_unnamed_namespace_header.hpp"

#include <cstdint>

namespace corpus
{
    std::int32_t total()
    {
        return hidden_helper() + nested_helper();
    }
}
