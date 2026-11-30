/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_returned_local_moved.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 non-compliant — MISRA C++:2023 Rule 6.8.2, std::move and std::forward of an object
 * of the function's own frame, returned under a reference return. Each is defined to be
 * 'static_cast< T && >' of its argument -- forward< T & > its lvalue -- so each hands the
 * caller a reference to the frame's object exactly as the cast does: a local under an
 * rvalue reference and under a reference to const, std::forward of a local as an rvalue and
 * as an lvalue, a by-value parameter, a member and an element of a local, a derived object
 * returned as its base, a function template's by-value parameter in its instantiation, and
 * the call inside a conditional and a comma. Until 2026-10-22 the call was read as a call:
 * Rule 6.8.1 reported the local, the by-value parameter, the base and the template's
 * parameter, and neither rule reported the member, the element, the conditional or the
 * comma (the user's answer of that day). Rule 6.8.1 reports none of them now.
 */
#include <cstdint>
#include <utility>

namespace corpus
{
    struct Base
    {
        std::int32_t value = 0;
    };

    struct Derived : Base
    {
        std::int32_t extra = 0;
    };

    struct Pair
    {
        std::int32_t first  = 0;
        std::int32_t second = 0;
    };

    std::int32_t&& a_local_moved()
    {
        std::int32_t local = 2;

        return std::move(local); //@ R342
    }

    const std::int32_t& a_local_moved_to_a_reference_to_const()
    {
        std::int32_t local = 2;

        return std::move(local); //@ R342
    }

    std::int32_t&& a_local_forwarded_as_an_rvalue()
    {
        std::int32_t local = 2;

        return std::forward<std::int32_t>(local); //@ R342 R474
    }

    std::int32_t& a_local_forwarded_as_an_lvalue()
    {
        std::int32_t local = 2;

        return std::forward<std::int32_t&>(local); //@ R342 R474
    }

    std::int32_t&& a_by_value_parameter_moved(std::int32_t given)
    {
        return std::move(given); //@ R342
    }

    std::int32_t&& a_member_of_a_local_moved()
    {
        Pair local;

        return std::move(local.second); //@ R342
    }

    std::int32_t&& an_element_of_a_local_moved()
    {
        std::int32_t numbers[2] = { 1, 2 }; //@ R399

        return std::move(numbers[1]); //@ R342
    }

    Base&& a_derived_local_as_its_base()
    {
        Derived local;

        return std::move(local); //@ R342
    }

    template <class T> T&& a_template_parameter_moved(T given)
    {
        return std::move(given); //@ R342
    }

    std::int32_t a_template_instantiated()
    {
        const std::int32_t& kept = a_template_parameter_moved<std::int32_t>(1);

        return kept;
    }

    const std::int32_t& moved_in_a_conditional(bool first)
    {
        static const std::int32_t fixed = 1;
        std::int32_t              local = 2;

        return first ? std::move(local) : std::move(fixed); //@ R342 R473
    }

    std::int32_t&& moved_after_a_comma(std::int32_t& counter)
    {
        std::int32_t local = 2;

        return (++counter, std::move(local)); //@ R342 R378
    }
} // namespace corpus
