/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_scope_and_form.cpp
* Description: Non-compliant C++ case: scope and form.
********************************************************************************
*/

/*
 * R328 / R338 / R355 / R359 / R380 / R385 / R393 / R454 non-compliant — MISRA
 * C++:2023 Rules 6.0.3, 6.5.2, 7.11.3, 8.2.1, 9.2.1, 9.5.2, 10.1.2 and 21.2.4.
 * Names declared straight into the global namespace; internal linkage given with
 * static rather than an anonymous namespace; a function decaying to a pointer
 * where nothing says so; a cast down from a virtual base without dynamic_cast; a
 * functional-notation conversion standing alone as a statement, in both its
 * spellings; a range initializer containing two calls; volatile where it
 * guarantees nothing; and the offsetof macro.
 *
 * This fixture is deliberately *not* wrapped in a namespace: Rule 6.0.3 is one of
 * the things it exists to test, so every declaration here is at global scope and
 * carries an R328 marker of its own.
 *
 * The cast at Rule 8.2.1 is written as a reinterpret_cast rather than a
 * static_cast. Clang rejects the static_cast form outright — "cannot cast via
 * virtual base", which is what the rule's own note predicts for a conforming
 * C++17 compiler — so the form that reaches the detector is the one the compiler
 * still accepts, and it draws Rule 8.2.5 as well.
 */
#include <array>
#include <cstddef>
#include <cstdint>

std::int32_t at_global_scope = 0;           //@ R328 R340

std::int32_t declared_globally();           //@ R328

static std::int32_t internal_by_static = 0; //@ R338 R340

static std::int32_t hidden_by_static()      //@ R338
{
    return internal_by_static;
}

struct Layout                               //@ R328
{
    std::int32_t first;
    std::int32_t second;
};

class Root                                  //@ R328
{
public:
    virtual ~Root() = default;
};

class Leaf : virtual public Root            //@ R328 R408
{
};

class Guard                                 //@ R328
{
public:
    explicit Guard(std::int32_t)
    {
    }
};

void plain_function();                      //@ R328

std::array<std::int32_t, 4> make_values();  //@ R328
std::array<std::int32_t, 4> doubled(std::array<std::int32_t, 4> values);    //@ R328

std::size_t member_offset()                 //@ R328
{
    return offsetof(Layout, second);        //@ R454
}

Leaf* down_from_virtual_base(Root* root)    //@ R328
{
    return reinterpret_cast<Leaf*>(root);   //@ R359 R363
}

bool address_is_set()                       //@ R328
{
    return plain_function != nullptr;       //@ R355
}

void conversion_as_statement()              //@ R328
{
    Guard{ 1 };                             //@ R380
    Guard(2);                               //@ R380
}

std::int32_t two_calls_in_range()           //@ R328
{
    std::int32_t total = 0;

    for (std::int32_t value : doubled(make_values()))   //@ R385
    {
        total = total + value;
    }

    return total;
}

void volatile_local()                       //@ R328
{
    volatile std::int32_t counter = 0;      //@ R393
    static_cast<void>(counter);
}

void volatile_parameter(volatile std::int32_t value);       //@ R328 R393
