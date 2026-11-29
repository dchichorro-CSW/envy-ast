/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_vararg_member.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 21.10.1 (R460).
********************************************************************************
*/

// R460 non-compliant (C++ Rule 21.10.1): std::va_list in a member, in sizeof and as a pointer
// parameter is a use of <cstdarg>'s features, as a variable of that type is.
#include <cstdarg>
#include <cstdint>

namespace corpus
{
struct Holder
{
    std::va_list ap;                                            //@ R460
};

std::uint32_t list_size();
std::uint32_t list_size()
{
    return static_cast<std::uint32_t>(sizeof(std::va_list));   //@ R460
}

void keep(std::va_list* p);                                     //@ R460
} // namespace corpus
