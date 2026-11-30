/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_ended_reused.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) compliant: an object a block ends, where nothing after the end reaches
// it through the variable that named it. The variable is given a new value first -- by
// name, through a reference bound to it or by a lambda that captures it -- or the object
// is created again in the same storage -- by a placement new on any expression, by an
// allocator, by
// memcpy, or by a call that could do any of these -- or
// only the pointer's value is used, or the end and the use are on different paths: a
// label, a case or a jump comes between. A destructor that ends
// nothing -- a scalar's, through a template -- ends nothing here either, and naming a
// static member or an enumerator through the pointer, or taking a member's address, reads
// nothing of the object.
#include <cstdint>
#include <cstring>
#include <memory>
#include <new>

namespace corpus
{
    struct Plain
    {
        static std::int32_t count; //@ R340
        static constexpr std::int32_t limit = 4;

        std::int32_t value = 0;

        static void tally()
        {
        }

        void touch()
        {
        }
    };

    void sink(std::int32_t value);

    void keep(const Plain* object);

    void release(void* storage);

    void rebuild(Plain* object);

    void deleted_then_given_a_new_object(Plain* object)
    {
        delete object;        //@ R456
        object = new Plain{}; //@ R456
        object->value = 1;
        delete object;        //@ R456
    }

    void deleted_then_cleared(Plain* object)
    {
        delete object;    //@ R456
        object = nullptr;
        keep(object);
    }

    void destroyed_then_created_again(Plain* object)
    {
        object->~Plain();
        ::new (object) Plain{}; //@ R457
        object->value = 1;
    }

    void destroyed_then_created_through_other_storage(Plain* object, void* storage)
    {
        object->~Plain();
        ::new (storage) Plain{}; //@ R457
        object->touch();
    }

    void destroyed_then_copied_over(Plain* object, const Plain& source)
    {
        object->~Plain();
        std::memcpy(static_cast<void*>(object), &source, sizeof(Plain)); //@ R303 R467
        sink(object->value);
    }

    void destroyed_then_constructed_by_an_allocator(Plain* object)
    {
        std::allocator<Plain> allocator;

        object->~Plain();
        std::allocator_traits<std::allocator<Plain>>::construct(allocator, object);
        object->touch();
    }

    void deleted_then_renewed_through_a_reference(Plain* object)
    {
        Plain*& renewed = object;

        delete object;         //@ R456
        renewed = new Plain{}; //@ R456
        object->value = 1;
        delete object;         //@ R456
    }

    void deleted_then_renewed_by_a_lambda(Plain* object)
    {
        auto renew = [&object]() { object = new Plain{}; }; //@ R456

        delete object; //@ R456
        renew();
        object->value = 1;
        delete object; //@ R456
    }

    void destroyed_then_handed_to_a_function(Plain* object)
    {
        object->~Plain();
        rebuild(object);
        object->touch();
    }

    template <typename T>
    void destroy_and_release(T* object)
    {
        object->~T();
        release(object);
    }

    void destroy_and_release_a_plain(Plain* object)
    {
        destroy_and_release(object);
    }

    void destroy_and_release_a_number(std::int32_t* number)
    {
        destroy_and_release(number);
    }

    void scalar_destroyed_at(std::int32_t* number)
    {
        std::destroy_at(number); //@ R457
        *number = 2;
    }

    void deleted_then_only_its_value_used(Plain* object, const Plain* other)
    {
        delete object; //@ R456

        if (object == other)
        {
            keep(other);
        }

        keep(object);
    }

    void label_between(Plain* object, bool again)
    {
        if (again)
        {
            goto reuse; //@ R386
        }

        delete object; //@ R456
        object = nullptr;

    reuse:
        keep(object);
    }

    void case_between(Plain* object, std::int32_t step)
    {
        switch (step)
        {
            case 0:
            {
                delete object; //@ R456
                break;
            }
            default:
            {
                object->value = 1;
                break;
            }
        }
    }

    void deleted_twice_trivially(std::int32_t* number)
    {
        delete number; //@ R456
        delete number; //@ R456
    }

    void members_that_read_nothing(Plain* object)
    {
        delete object; //@ R456
        sink(object->count);
        object->tally();
        sink(object->limit);

        const std::int32_t* inside = &object->value; //@ R302
        static_cast<void>(inside);
    }

    void static_member_after_the_destructor(Plain* object)
    {
        object->~Plain();
        sink(object->count);
    }
} // namespace corpus
