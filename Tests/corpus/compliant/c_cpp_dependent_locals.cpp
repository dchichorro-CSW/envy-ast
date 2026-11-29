/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_dependent_locals.cpp
* Description: Compliant case for MISRA C++:2023 Rule 11.6.1 (R401).
********************************************************************************
*/

//@std c++20
/*
 * R401 compliant — MISRA C++:2023 Rule 11.6.1 and a local of dependent type defined in
 * a template's pattern with no initializer. In the pattern its type is not yet a class,
 * so the rule's class-type exemption could not apply, and Clang builds no initializer
 * for it until the template is instantiated; but every instantiation here is a class
 * type, which its default constructor initializes. A specialization of a class template
 * — std::vector< T >, as ImGui writes 'ImVector< ITEM_TYPE > new_items;', and a struct
 * template of the project's, as fmt writes 'decimal_fp< T > ret_value;' — is a class in
 * every instantiation; a template parameter, a member type named through one and a
 * generic lambda's 'decltype' are classes in these. The instantiations answer, and the
 * pattern is not asked.
 *
 * C++20, so that every template here is read whether or not it is instantiated: on the
 * Microsoft target C++17 delays parsing them, and a template with no body to read would
 * pass here for that reason alone.
 */
#include <cstddef>
#include <cstdint>
#include <string>
#include <type_traits>
#include <vector>

namespace corpus
{
void take(const std::string& text);
void take_count(std::size_t count);

template <typename T>
struct Decimal
{
    T            significand{};
    std::int32_t exponent = 0;
};

template <typename T>
std::size_t specialization_of_a_library_template(const T& first)
{
    std::vector<T> items;

    items.push_back(first);

    return items.size();
}

template <typename T>
std::int32_t specialization_of_a_project_template(const T& significand)
{
    Decimal<T> value;

    value.significand = significand;

    return value.exponent;
}

template <typename C>
void member_type_of_a_parameter(const C& texts)
{
    typename C::value_type first;

    if (!texts.empty())
    {
        first = texts.front();
    }
    take(first);
}

template <typename T>
void template_parameter(const T& given)
{
    T copy;

    copy = given;
    take(copy);
}

template <typename T>
class Holder
{
public:
    void keep(const T& given)
    {
        T held;

        held = given;
        take(held);
    }
};

inline void generic_lambda(const std::string& text)
{
    const auto copied = [](const auto& given)
    {
        std::remove_cvref_t<decltype(given)> copy;

        copy = given;
        take(copy);
    };

    copied(text);
}

inline void generic_lambda_over_a_specialization(const std::int32_t given)
{
    const auto counted = [](auto value)
    {
        std::vector<decltype(value)> values;

        values.push_back(value);
        take_count(values.size());
    };

    counted(given);
}

void drive()
{
    const std::string              text;
    const std::vector<std::string> texts;
    const std::int32_t             significand = 1;
    Holder<std::string>            holder;

    take_count(specialization_of_a_library_template(significand));
    take_count(static_cast<std::size_t>(specialization_of_a_project_template(significand)));
    member_type_of_a_parameter(texts);
    template_parameter(text);
    holder.keep(text);
    generic_lambda(text);
    generic_lambda_over_a_specialization(significand);
}
} // namespace corpus
