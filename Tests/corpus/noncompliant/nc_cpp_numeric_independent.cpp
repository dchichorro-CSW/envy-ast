/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_numeric_independent.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

/*
 * R352 — MISRA C++:2023 Rule 7.0.6 over arguments whose parameter IS
 * overload-independent: no overload added elsewhere can change the call, so the argument
 * is judged by the ordinary clauses, as a variable's initializer is -- and widening a
 * computed value is still a finding there. A qualified member call with one overload, a
 * call through a pointer to member function and through a pointer to function, a lambda
 * called, and a std::function called, each given a narrow sum where the parameter is
 * 64-bit; and a qualified member call given a signed value where its every overload
 * takes an unsigned one.
 */
#include <cstddef>
#include <cstdint>
#include <functional>

namespace corpus
{
    struct Store
    {
        void put(std::int64_t value);
        void reserve(std::size_t size);
        void reserve(std::size_t size, std::int32_t hint);
        void fill(std::int32_t s32);
    };

    void Store::fill(std::int32_t s32)
    {
        this->put(s32 + s32); //@ R352
    }

    void put_free(std::int64_t value);

    void independent(Store& store, std::int32_t s32, const std::function<void(std::int64_t)>& sink)
    {
        void (Store::*member)(std::int64_t) = &Store::put;
        void (*pointer)(std::int64_t)       = &put_free;
        const auto take = [](std::int64_t value) { static_cast<void>(value); };

        (store.*member)(s32 + 1); //@ R352
        pointer(s32 + 1);         //@ R352
        take(s32 + 1);            //@ R352
        sink(s32 + 1);            //@ R352
        store.reserve(s32);       //@ R352
    }
} // namespace corpus
