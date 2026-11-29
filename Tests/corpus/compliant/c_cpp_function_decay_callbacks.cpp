/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_function_decay_callbacks.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.11.3 (R355).
********************************************************************************
*/

/*
 * R355 compliant — MISRA C++:2023 Rule 7.11.3 over a function passed as a callback.
 * Each argument below initializes a parameter of pointer-to-function type, which the
 * standard's own example counts as an assignment to an object of that type: a free
 * function's parameter, a member function's, a constructor's, an overloaded
 * operator's, a lambda's and a function template's that deduces the pointer; a
 * parameter that is a reference to such a pointer, which binds a temporary pointer;
 * a default argument; and calls made through a pointer to function and through a
 * pointer to member function, whose parameters are read off the type called.
 *
 * These are the shapes the C++ reference builds were reported for until 2026-10-18 —
 * comparators handed to a sort, an input callback, a getter handed to a list and a
 * buffer constructed with the function that grows it.
 */
#include <algorithm>
#include <cstdint>
#include <vector>

namespace corpus
{
using Visitor  = void (*)(std::int32_t value);
using Ordering = bool (*)(std::int32_t left, std::int32_t right);

bool ascending(std::int32_t left, std::int32_t right);
void record(std::int32_t value);

void visit_all(const std::vector<std::int32_t>& values, Visitor visitor);
void visit_later(const Visitor& visitor);
void visit_default(Visitor visitor = record);
void sort_with(std::vector<std::int32_t>& values, Ordering ordering);

class Buffer
{
public:
    Buffer(Visitor grow, std::int32_t size);

    void on_change(Visitor visitor);

    Buffer& operator<<(Visitor visitor);
};

template <typename Function>
void apply(Function function, std::int32_t value)
{
    function(value);
}

void passes_to_parameters(std::vector<std::int32_t>& values)
{
    std::sort(values.begin(), values.end(), ascending);
    sort_with(values, ascending);
    visit_all(values, record);
    visit_later(record);
    visit_default();
    apply(record, 1);

    Buffer buffer(record, 4);
    Buffer braced{ record, 8 };

    buffer.on_change(record);
    buffer << record;
    braced << record;

    const auto sink = [](Visitor visitor) { visitor(0); };
    sink(record);
}

void passes_through_pointers(Buffer& buffer, void (*forward)(Visitor),
                             void (Buffer::*member)(Visitor))
{
    forward(record);
    (buffer.*member)(record);
}
} // namespace corpus
