/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_returned_local_cast_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 compliant — MISRA C++:2023 Rule 6.8.2, casts and conditionals over storage the
 * function's frame does not own: a static object, the caller's object a reference or a
 * pointer parameter reaches, the object a member function is called on. And three
 * returns that hand the caller no pointer or reference to the frame at all: a value
 * made by a cast, a conditional returned by value, and the address of a local
 * converted to bool, which is a truth value -- reported until 2026-10-22, the
 * conversion's own finding beside it.
 */
#include <cstdint>

namespace corpus
{
    struct Base
    {
        std::int32_t value = 0;
    };

    struct Derived : Base
    {
        std::int32_t extra = 0;

        const Base* as_base() const
        {
            return static_cast<const Base*>(this);
        }

        const std::int32_t* address_of_a_member() const
        {
            return static_cast<const std::int32_t*>(&extra);
        }
    };

    const std::int32_t* address_of_a_static_cast()
    {
        static const std::int32_t fixed = 0;

        return static_cast<const std::int32_t*>(&fixed);
    }

    const std::int32_t* parameter_object_cast(const std::int32_t& given)
    {
        return static_cast<const std::int32_t*>(&given);
    }

    std::int32_t&& rvalue_parameter_cast(std::int32_t&& given)
    {
        return static_cast<std::int32_t&&>(given);
    }

    const Base& parameter_object_as_its_base(const Derived& given)
    {
        return static_cast<const Base&>(given);
    }

    const std::int32_t* pointer_parameter_cast(const std::int32_t* given)
    {
        return static_cast<const std::int32_t*>(given);
    }

    std::int64_t value_made_by_a_cast()
    {
        const std::int32_t number = 7;

        return static_cast<std::int64_t>(number);
    }

    const std::int32_t* one_of_two_statics(bool first)
    {
        static const std::int32_t one = 1;
        static const std::int32_t two = 2;

        return first ? &one : &two;
    }

    const std::int32_t& one_of_two_parameter_objects(bool first, const std::int32_t& one,
                                                     const std::int32_t& two)
    {
        return first ? one : two;
    }

    std::int32_t one_of_two_locals_by_value(bool first)
    {
        const std::int32_t one = 1;
        const std::int32_t two = 2;

        return first ? one : two;
    }

    bool address_of_a_local_as_a_truth_value()
    {
        const std::int32_t number = 0;

        return &number; //@ R348
    }
} // namespace corpus
