/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_dependent_locals.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 11.6.1 (R401).
********************************************************************************
*/

//@std c++20
/*
 * R401 non-compliant — MISRA C++:2023 Rule 11.6.1 for a local of dependent type
 * defined in a template's pattern with no initializer, where an instantiation makes it
 * a type that is not a class. The pattern is not asked; the instantiations are, each at
 * the pattern's place, and one is enough: a template instantiated with std::int32_t
 * and with std::string is a finding. A generic lambda's call operator is a template
 * whose specializations the traversal never reaches, so they are asked for it — called
 * directly, written in a function template, and nested, with the outer lambda's type
 * reaching the inner one through a capture and through an alias.
 *
 * Two shapes are left unmarked on purpose, the user's decision of 2026-10-18: a template
 * nothing instantiates, and a generic lambda nothing calls, have no instantiation to
 * answer, and the pattern is not asked. They are kept here rather than in compliant/ so
 * that reversing the reading moves a line to a marker.
 *
 * C++20, so that every template here is read whether or not it is instantiated.
 */
#include <cstdint>
#include <string>
#include <vector>

namespace corpus
{
void take(std::int32_t value);
void take_text(const std::string& text);

template <typename T>
void template_parameter(const T& given)
{
    T copy;                                 //@ R401

    copy = given;
    take(copy);
}

template <typename T>
void instantiated_twice(const T& given)
{
    T copy;                                 //@ R401

    copy = given;
    static_cast<void>(copy);
}

template <typename C>
void member_type_of_a_parameter(const C& values)
{
    typename C::value_type first;           //@ R401

    first = values.front();
    take(first);
}

template <typename T>
class Counter
{
public:
    void count(const T& given)
    {
        T counted;                          //@ R401

        counted = given;
        take(counted);
    }
};

inline void generic_lambda(const std::int32_t given)
{
    const auto copied = [](auto value)
    {
        decltype(value) copy;               //@ R401

        copy = value;
        take(copy);
    };

    copied(given);
}

template <typename T>
void generic_lambda_in_a_template(const T& given)
{
    const auto copied = [](auto value)
    {
        decltype(value) copy;               //@ R401

        copy = value;
        take(copy);
    };

    copied(given);
}

inline void nested_through_a_capture(const std::int32_t given)
{
    const auto outer = [](const auto first)
    {
        const auto inner = [first](const auto second)
        {
            decltype(first + second) sum;   //@ R401

            sum = first + second;
            take(sum);
        };

        inner(first);
    };

    outer(given);
}

inline void nested_through_an_alias(const std::int32_t given)
{
    const auto outer = [](auto first)
    {
        using First = decltype(first);

        const auto inner = [](const auto second)
        {
            First copy;                     //@ R401

            copy = second;
            take(copy);
        };

        inner(first);
    };

    outer(given);
}

// The two readings: nothing instantiates the template, and nothing calls the lambda.
template <typename T>
void never_instantiated(const T& given)
{
    T copy;

    copy = given;
    take(copy);
}

inline void never_called()
{
    const auto copied = [](auto value)
    {
        decltype(value) copy;

        copy = value;
        take(copy);
    };

    static_cast<void>(copied);
}

void drive()
{
    const std::int32_t               value = 1;
    const std::string                text;
    const std::vector<std::int32_t> values{ 1 };
    Counter<std::int32_t>            counter;

    template_parameter(value);
    instantiated_twice(value);
    instantiated_twice(text);
    member_type_of_a_parameter(values);
    counter.count(value);
    generic_lambda(value);
    generic_lambda_in_a_template(value);
    nested_through_a_capture(value);
    nested_through_an_alias(value);
    take_text(text);
}
} // namespace corpus
