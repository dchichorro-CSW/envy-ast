/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_string_prefixes.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 5.13.7 (R325).
********************************************************************************
*/

/*
 * R325 non-compliant — MISRA C++:2023 Rule 5.13.7. String literals carrying
 * different encoding prefixes must not be concatenated.
 *
 * All three cases here join a *prefixed* literal to an *unprefixed* one, and that
 * is not an accident: joining two different non-empty prefixes is already
 * ill-formed in C++17, so the compiler rejects it and no detector is needed. What
 * remains is exactly the case the rule is stricter about than the language — the
 * concatenation is legal, and takes the prefixed half's encoding, so the bytes
 * produced are not the ones the unprefixed half suggests.
 */
#include <cstdint>

namespace corpus
{
const char* mixed_utf8()
{
    return u8"start" "end";                 //@ R325
}

const wchar_t* mixed_wide()
{
    return L"start" "end";                  //@ R325
}

const char16_t* mixed_utf16()
{
    return u"start" "end";                  //@ R325
}
} // namespace corpus
