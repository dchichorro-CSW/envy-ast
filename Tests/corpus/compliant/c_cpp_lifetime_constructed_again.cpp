/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_constructed_again.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

//@std c++20
// R341 (C++ 6.8.1) compliant: std::construct_at creates an object again in the storage an
// explicit destructor or std::destroy_at left behind, so what follows reaches a live
// object -- whether it names the variable the end was written on or not.
#include <cstdint>
#include <memory>

namespace corpus
{
    struct Plain
    {
        std::int32_t value = 0;
    };

    void destroyed_at_then_constructed_at(Plain* object)
    {
        std::destroy_at(object);   //@ R457
        std::construct_at(object); //@ R303
        object->value = 2;
    }

    void destructor_then_constructed_at(Plain* object)
    {
        object->~Plain();
        std::construct_at(object, Plain{ 3 }); //@ R303
        object->value = 4;
    }

    void destroyed_then_constructed_through_another_pointer(Plain* object, Plain* same)
    {
        std::destroy_at(object); //@ R457
        std::construct_at(same); //@ R303
        object->value = 5;
    }
} // namespace corpus
