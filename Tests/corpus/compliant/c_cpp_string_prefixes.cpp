/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_string_prefixes.cpp
* Description: Compliant case for MISRA C++:2023 Rule 5.13.7 (R325).
********************************************************************************
*/

/*
 * R325 compliant: concatenated string literals all carry the same encoding
 * prefix, or none at all. The raw-string marker is not an encoding prefix, so an
 * ordinary literal may be joined to a raw one — the guard that stops the detector
 * from reading R as one.
 */
#include <cstdint>

namespace corpus
{
const char* unprefixed()
{
    return "start" "end";
}

const wchar_t* both_wide()
{
    return L"start" L"end";
}

const char* raw_is_not_a_prefix()
{
    return "path: " R"(C:\temp)";
}
} // namespace corpus
