/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_predicate_explicit_object.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.3.1 (R472).
********************************************************************************
*/

//@std c++23
/*
 * R472 compliant — MISRA C++:2023 Rule 28.3.1, C++23 call operators with an explicit
 * object parameter, which take the object as const and are callable on a const object
 * whatever CXXMethodDecl::isConst says of them: a member template taking the rest as a
 * pack, a plain one, and a generic lambda written the same way. The explicit object is
 * not one of the arguments the library calls a predicate with.
 */
#include <algorithm>
#include <cstdint>
#include <vector>

namespace corpus
{
struct AnyPositive
{
    template <typename... Rest>
    bool operator()(this const AnyPositive& self, Rest... values)
    {
        static_cast<void>(self);
        return ((values > 0) || ...);
    }
};

struct Even
{
    bool operator()(this const Even& self, std::int32_t value)
    {
        static_cast<void>(self);
        return (value % 2) == 0;
    }
};

bool explicit_objects(const std::vector<std::int32_t>& values)
{
    const bool positive = std::any_of(values.cbegin(), values.cend(), AnyPositive{});
    const bool even     = std::any_of(values.cbegin(), values.cend(), Even{});
    const bool small    = std::any_of(values.cbegin(), values.cend(), [](this const auto& self, auto... value) {
        static_cast<void>(self);
        return ((value < 10) && ...);
    });
    return positive && even && small;
}
} // namespace corpus
