/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_returned_local_cast.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 non-compliant — MISRA C++:2023 Rule 6.8.2, a pointer or a reference to one of
 * the function's own automatic objects handed back through a cast that keeps the
 * storage: to another pointer type, to a reference of another value category, to a
 * base class, adding or removing a qualifier. The cast changes how the caller may use
 * what it receives and nothing about whose storage it is, so the object is still
 * destroyed as the function returns. Until 2026-10-22 none of these was reported.
 */
#include <cstdint>
#include <memory>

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

    std::int32_t* address_cast_to_its_own_type()
    {
        std::int32_t number = 0;

        return static_cast<std::int32_t*>(&number); //@ R342
    }

    std::int32_t&& local_cast_to_an_rvalue_reference()
    {
        std::int32_t number = 0;

        return static_cast<std::int32_t&&>(number); //@ R342
    }

    std::int32_t&& parameter_cast_to_an_rvalue_reference(std::int32_t given)
    {
        return static_cast<std::int32_t&&>(given); //@ R342
    }

    void* address_cast_to_void()
    {
        std::int32_t number = 0;

        return static_cast<void*>(&number); //@ R342
    }

    const std::int32_t* address_cast_to_const()
    {
        std::int32_t number = 0;

        return const_cast<const std::int32_t*>(&number); //@ R342
    }

    std::int32_t& const_cast_away_from_a_local()
    {
        const std::int32_t number = 0;

        return const_cast<std::int32_t&>(number); //@ R342 R361
    }

    Base* address_of_a_derived_local_as_its_base()
    {
        Derived object;

        return static_cast<Base*>(&object); //@ R342
    }

    Base& derived_local_as_a_reference_to_its_base()
    {
        Derived object;

        return static_cast<Base&>(object); //@ R342
    }

    std::int32_t& member_reached_through_a_cast()
    {
        Derived object;

        return static_cast<Base&>(object).value; //@ R342
    }

    std::int32_t* addressof_then_cast()
    {
        std::int32_t number = 0;

        return static_cast<std::int32_t*>(std::addressof(number)); //@ R342
    }

    std::int32_t* decayed_array_cast()
    {
        std::int32_t numbers[2] = { 0, 1 }; //@ R399

        return static_cast<std::int32_t*>(numbers); //@ R342
    }

    std::int32_t* c_style_cast_of_an_address()
    {
        std::int32_t number = 0;

        return (std::int32_t*)&number; //@ R342 R360
    }

    void address_thrown_through_a_cast()
    {
        std::int32_t number = 0;

        throw static_cast<std::int32_t*>(&number); //@ R342 R427
    }

    template <typename T>
    T* address_of_a_template_local()
    {
        T object{};

        return static_cast<T*>(&object); //@ R342
    }

    std::int32_t* instantiated_by_value()
    {
        return address_of_a_template_local<std::int32_t>();
    }
} // namespace corpus
