/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_shadowing_scopes_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.4.1 (R334).
********************************************************************************
*/

/*
 * R334 compliant — MISRA C++:2023 Rule 6.4.1. Each name below is declared again
 * further on, and none of the later declarations hides it, because the first is in
 * no scope that encloses the second:
 *
 *   - a parameter of a function type written inside a declarator -- an alias, a
 *     typedef, a pointer-to-function member or local -- is in a prototype scope
 *     that ends with its declarator, and so is a parameter of a declaration that
 *     defines nothing;
 *   - a lambda's parameters and its init-captures are in the lambda's own scope;
 *   - a data member of a class template instantiation, or of a specialization, is
 *     in that class's scope, like any other member;
 *   - a global declared after a function is not one the function can find; the
 *     definition of a static data member adds nothing to the global scope; and a
 *     block-scope extern declaration names the global rather than hiding it;
 *   - a using-declaration in a derived class that names a member of its base -- a
 *     data member, a static one or an enumerator of the base's own enumeration --
 *     declares nothing: only one that brings a variable in from a namespace counts as
 *     declared where it is written.
 *
 * Until 2026-10-17 the first three were recorded in the scope around them, where
 * each later declaration read as hiding them -- 185 of spdlog's 191 findings -- and
 * each of the last three was reported as hiding the global of its name.
 */
#include <cstdint>

namespace corpus
{
using Visitor = void (*)(std::int32_t visited);
typedef void (*Callback)(std::int32_t payload);

struct Hooks
{
    void (*notify)(std::int32_t code);
};

void declared_only(std::int32_t later_name);

void uses_the_names(std::int32_t visited, std::int32_t payload, std::int32_t code,
                    std::int32_t later_name)
{
    void (*local_hook)(std::int32_t argument) = nullptr; //@ R302

    static_cast<void>(local_hook);
    {
        std::int32_t argument = visited + payload + code + later_name; //@ R302

        static_cast<void>(argument);
    }
}

const auto scaled = [](std::int32_t factor) { return factor * 2; };

void after_the_lambdas(std::int32_t factor)
{
    const auto offset = [step = 3](std::int32_t base) { return base + step; };
    {
        const std::int32_t base = offset(factor) + scaled(factor);
        const std::int32_t step = base; //@ R302

        static_cast<void>(step);
    }
}

template <typename T>
struct Box
{
    T held;
};

template <typename T>
struct Pair
{
    T first_part;
};

template <>
struct Pair<char>
{
    std::int32_t only_part;
};

template <typename T>
struct Pair<T*>
{
    T* pointed_part;
};

const Box<std::int32_t> boxed{ 1 };
const Pair<std::int32_t> paired{ 2 };
const Pair<char> special{ 3 };

std::int32_t after_the_classes(std::int32_t held, std::int32_t first_part,
                               std::int32_t only_part, std::int32_t pointed_part)
{
    return held + first_part + only_part + pointed_part + boxed.held + paired.first_part +
           special.only_part;
}

struct Counted
{
    static std::int32_t tally;                  //@ R340
};

std::int32_t Counted::tally = 0;                //@ R340

std::int32_t declared_before_the_global()
{
    const std::int32_t defined_later = 1;

    return defined_later + Counted::tally;
}

std::int32_t defined_later = 0;                 //@ R340

std::int32_t names_the_global()
{
    extern std::int32_t defined_later;

    return defined_later;
}

struct Gauge
{
    enum Mode
    {
        idle,
        busy
    };

    static std::int32_t shared;                 //@ R340
    std::int32_t        reading;
};

std::int32_t Gauge::shared = 0;                 //@ R340

std::int32_t reading = 0;                       //@ R340
std::int32_t shared  = 0;                       //@ R340
std::int32_t idle    = 0;                       //@ R340

struct Dial : Gauge
{
    using Gauge::idle;
    using Gauge::reading;
    using Gauge::shared;
};

std::int32_t read_dial(const Dial& dial)
{
    return dial.reading + Dial::shared + static_cast<std::int32_t>(Dial::idle) + reading +
           shared + idle;
}
} // namespace corpus
