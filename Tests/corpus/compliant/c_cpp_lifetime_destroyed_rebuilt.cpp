/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_destroyed_rebuilt.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

//@std c++20
// R341 (C++ 6.8.1) compliant: an object destroyed by name, or by std::destroy_at of its
// address, and created again in its own storage by std::construct_at before its scope
// ends, so the destructor its scope runs finds a live object. The address handed to
// construct_at is how the object is made again, and the rule follows the variable no
// further.
#include <cstdint>
#include <memory>

namespace corpus
{
    struct Counted
    {
        std::int32_t value = 0;

        ~Counted();
    };

    void destructor_then_constructed_at()
    {
        Counted local;

        local.~Counted();
        std::construct_at(&local); //@ R303
    }

    void destroyed_at_then_constructed_at()
    {
        Counted local;

        std::destroy_at(&local);   //@ R457
        std::construct_at(&local); //@ R303
    }

    void destroyed_at_addressof_then_constructed_at()
    {
        Counted local;

        std::destroy_at(std::addressof(local));   //@ R457
        std::construct_at(std::addressof(local)); //@ R303
    }
} // namespace corpus
