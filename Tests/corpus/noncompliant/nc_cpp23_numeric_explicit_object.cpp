/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp23_numeric_explicit_object.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

//@std c++23
/*
 * R352 — MISRA C++:2023 Rule 7.0.6 over a C++23 member function with an explicit object
 * parameter, called by its name alone inside the class. The call is the unqualified one
 * the standard's own example calls extensible, exactly as the same call to a member with
 * an implicit object parameter is, so each argument must have its parameter's own type.
 * Clang writes every call to such a function as a plain call with the object as its first
 * argument, the implicit '*this' here, and nothing else says the call was unqualified.
 *
 * The same function called on a named object, on 'this->', and through the object
 * parameter inside the function itself is a qualified member call: non-extensible, and
 * with one overload callable with two arguments its parameters are overload-independent,
 * so a constant the parameter can hold is compliant there. An explicit object parameter
 * taken by value copies '*this' first, and the call is unqualified all the same.
 */
#include <cstddef>
#include <cstdint>

namespace corpus
{
    struct Store
    {
        void set(this Store& self, std::size_t index, std::int32_t value);
        void put(this Store self, std::size_t index, std::int32_t value);
        void mark(std::size_t index, std::int32_t value);
        void inside();
        void forward(this Store& self, std::size_t index);
    };

    void Store::inside()
    {
        set(42, 1);  //@ R352
        put(42, 1);  //@ R352
        mark(42, 1); //@ R352
        this->set(42, 1);
    }

    void Store::forward(this Store& self, std::size_t index)
    {
        self.set(index, 1);
        self.set(42, 1);
    }

    void outside(Store& store)
    {
        store.set(42, 1);
        store.put(42, 1);
    }
} // namespace corpus
