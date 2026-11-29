/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_scope_and_form.cpp
* Description: Compliant C++ case: scope and form.
********************************************************************************
*/

/*
 * Compliant for the scope, linkage and form rules, and a guard for each way they
 * could over-reach:
 *
 *  - Every name lives in a namespace, which is what Rule 6.0.3 asks; an anonymous
 *    namespace gives internal linkage without the several other meanings static
 *    carries (Rule 6.5.2), and names inside it are permitted at global scope
 *    because they have no external linkage.
 *  - Taking a function's address explicitly, and assigning it to an object of
 *    pointer-to-function type, are the two contexts Rule 7.11.3 permits.
 *  - There is no cast down from a virtual base here, and no virtual base at all:
 *    Rule 13.1.1 advises against virtual inheritance outright, so the compliant
 *    form of Rule 8.2.1's dynamic_cast has nowhere to stand. The pair is in
 *    nc_cpp_scope_and_form.cpp, where both rules report.
 *  - A functional-notation conversion given a name is a declaration, not a
 *    statement, so Rule 9.2.1 does not apply to it — which is the whole point of
 *    that rule, since the unnamed form releases the guard immediately.
 *  - A range initializer with one call is what Rule 9.5.2 allows.
 *  - volatile on a pointer's target is the form that means something (Rule
 *    10.1.2).
 */
#include <array>
#include <cstdint>
#include <mutex>

namespace corpus
{
    namespace
    {
        // No mutable variable here: Rule 6.7.2 calls anything defined at namespace
        // scope a global, and an anonymous namespace is still namespace scope. What
        // the anonymous namespace demonstrates is Rule 6.5.2 — internal linkage
        // without the several other meanings static carries.
        constexpr std::int32_t internal_limit = 4;

        std::int32_t internal_bound()
        {
            return internal_limit;
        }
    } // namespace

    void plain_function();

    std::array<std::int32_t, 4> make_values();

    using Handler = void (*)();

    Handler address_of_function()
    {
        return &plain_function;
    }

    void assigns_a_pointer()
    {
        Handler handler = plain_function;
        handler();
    }

    void named_guard(std::mutex& m)
    {
        const std::lock_guard<std::mutex> guard{ m };
        static_cast<void>(guard);
    }

    std::int32_t one_call_in_range()
    {
        std::int32_t total = 0;

        for (std::int32_t value : make_values())
        {
            total = total + value;
        }

        return total + internal_bound();
    }

    // const volatile: reading a register is not writing it, and Rule 10.1.1 asks
    // for the qualifier wherever the function does not change the target.
    std::int32_t read_register(const volatile std::int32_t* address)
    {
        return *address;
    }
} // namespace corpus
