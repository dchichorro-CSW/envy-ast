/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lambda_pointer_parameters.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.11.3 (R355).
********************************************************************************
*/

/*
 * R355 compliant — MISRA C++:2023 Rule 7.11.3 over a lambda passed to a parameter of
 * pointer-to-function type. The standard's example counts a function handed to such a
 * parameter as an assignment to an object of that type, and a lambda converted to the
 * pointer is read the same way, as its `void ( *p )() = lam;` is: a free function's
 * parameter, a member function's, a constructor's and an overloaded operator's, a parameter
 * that is a reference to a pointer, a call through a pointer to function, and the lambda
 * written where it is passed.
 */
#include <cstdint>
#include <vector>

namespace corpus
{
using Visitor  = void (*)(std::int32_t value);
using Ordering = bool (*)(std::int32_t left, std::int32_t right);

void visit_all(const std::vector<std::int32_t>& values, Visitor visitor);
void visit_later(const Visitor& visitor);
void sort_with(std::vector<std::int32_t>& values, Ordering ordering);

class Registry
{
public:
    explicit Registry(Visitor first);

    void add(Visitor visitor);

    Registry& operator<<(Visitor visitor);
};

void passes_lambdas(std::vector<std::int32_t>& values, void (*forward)(Visitor))
{
    const auto record = [](std::int32_t value) { static_cast<void>(value); };

    visit_all(values, record);
    visit_later(record);
    sort_with(values, [](std::int32_t left, std::int32_t right) { return left < right; });

    Registry registry(record);
    Registry braced{ [](std::int32_t value) { static_cast<void>(value); } };

    registry.add(record);
    registry << record;
    braced << record;
    forward(record);
}
} // namespace corpus
