/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lifetime_ended_explicitly.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) non-compliant: an object a block ends explicitly -- delete, delete[],
// free, std::destroy_at or a destructor called by name -- and then reaches again through
// the same variable. The standard's own two shapes are first, written afresh: a
// destructor called through a pointer and then a member function of the object called,
// and a deletion followed by a read through the pointer. A destructor that does nothing
// still ends the lifetime, so the trivial class counts as well. Deleting again where the
// destructor does something runs it on an object that no longer exists, and returning
// the pointer once its object is gone hands the caller a pointer to nothing.
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <memory>

namespace corpus
{
    struct Plain
    {
        std::int32_t value = 0;

        void touch()
        {
        }
    };

    struct Owning
    {
        std::int32_t value = 0;

        ~Owning()
        {
            value = 1;
        }
    };

    void sink(std::int32_t value);

    void destructor_then_member(Plain* object)
    {
        object->~Plain();
        object->touch(); //@ R341
    }

    void deleted_then_read()
    {
        std::int32_t* number = new std::int32_t{ 42 }; //@ R456

        delete number;        //@ R456
        std::cout << *number; //@ R341
    }

    void deleted_then_written(Plain* object)
    {
        delete object;      //@ R456
        object->value = 3;  //@ R341
    }

    void array_deleted_then_element_written(std::int32_t* numbers)
    {
        delete[] numbers;   //@ R456
        numbers[1] = 2;     //@ R341
    }

    void qualified_destructor_then_read(Plain* object)
    {
        object->Plain::~Plain();
        sink(object->value); //@ R341
    }

    void destroyed_at_then_written(Owning* object)
    {
        std::destroy_at(object); //@ R457
        object->value = 2;       //@ R341
    }

    void freed_then_written(std::int32_t* number)
    {
        std::free(number); //@ R456
        *number = 1;       //@ R341
    }

    void object_destroyed_then_written()
    {
        Plain local;

        local.~Plain();
        local.value = 1; //@ R341
    }

    void deleted_twice(Owning* object)
    {
        delete object; //@ R456
        delete object; //@ R456 R341
    }

    void destroyed_then_deleted(Owning* object)
    {
        object->~Owning();
        delete object; //@ R456 R341
    }

    Plain* deleted_then_returned(Plain* object)
    {
        delete object; //@ R456

        return object; //@ R341
    }

    void deleted_then_reached_in_a_branch(Plain* object, bool again)
    {
        delete object; //@ R456

        if (again)
        {
            object->touch(); //@ R341
        }
    }
} // namespace corpus
