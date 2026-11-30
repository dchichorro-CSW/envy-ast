/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnecessary_write_lambda_template.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 non-compliant — MISRA C++:2023 Rule 0.1.1 in lambdas and templates. A lambda's
 * body is a function of its own; a generic lambda is asked through each of its
 * specializations; a function template and a member of a class template are asked in
 * each instantiation the unit makes and reported once, at the pattern's place, where all
 * of them agree. A range-based for's variable is written on every pass, and a value
 * written over it before it is read is overwritten.
 */
#include <cstdint>

namespace corpus
{
std::int32_t produce(std::int32_t seed);
void consume(std::int32_t value);

std::int32_t in_a_lambda(std::int32_t start)
{
    auto doubled = [](std::int32_t value) {
        std::int32_t result = value;
        result = value * 2; //@ R302
        return result;
    };

    return doubled(start);
}

void in_a_generic_lambda()
{
    auto twice = [](auto value) {
        std::int32_t spare = produce(1);
        spare = produce(2); //@ R302
        consume(spare);
        return value;
    };

    consume(twice(1));
    consume(static_cast<std::int32_t>(twice(2L)));
}

template <typename T>
T in_a_function_template(T value)
{
    T result = value;
    result = value + value; //@ R302
    return result;
}

template <typename T>
struct Holder
{
    T held;

    T twice() const
    {
        T result = held;
        result = held + held; //@ R302
        return result;
    }
};

std::int32_t use_templates()
{
    const Holder<std::int32_t> small{ 1 };
    const Holder<std::int64_t> large{ 2 };

    return in_a_function_template<std::int32_t>(1) +
           static_cast<std::int32_t>(in_a_function_template<std::int64_t>(std::int64_t{ 2 })) +
           small.twice() + static_cast<std::int32_t>(large.twice());
}

void loop_variable(const std::int32_t (&values)[3])
{
    for (std::int32_t value : values)
    {
        consume(value);
        value = 0; //@ R302
    }
}
} // namespace corpus
