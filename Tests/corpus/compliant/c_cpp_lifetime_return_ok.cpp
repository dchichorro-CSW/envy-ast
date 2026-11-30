/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_return_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) compliant: returns that hand the caller something still alive. The
// caller's own object, an object of static storage reached through a local reference or
// pointer, a view of a string that outlives the call, a pointer into a static buffer, and
// a string returned by value, which the caller owns.
#include <cstdint>
#include <string>
#include <string_view>

namespace corpus
{
    const std::string g_text = "kept";

    const std::string& callers_object(const std::string& text)
    {
        return text;
    }

    std::int32_t& static_through_a_reference()
    {
        static std::int32_t kept      = 0; //@ R339
        std::int32_t&       reference = kept;

        return reference;
    }

    const std::int32_t* static_through_a_pointer()
    {
        static const std::int32_t kept    = 1;
        const std::int32_t*       pointer = &kept;

        return pointer;
    }

    std::string_view view_of_a_lasting_string()
    {
        return g_text;
    }

    const char* pointer_into_a_static_buffer()
    {
        static const char buffer[] = "kept";

        return buffer;
    }

    std::string text_by_value()
    {
        std::string text = "abc";

        return text;
    }
} // namespace corpus
