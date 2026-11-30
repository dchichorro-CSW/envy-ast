/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_numeric_arguments.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

/*
 * R352 — MISRA C++:2023 Rule 7.0.6 over arguments whose parameter is not
 * overload-independent, each of which must have exactly the parameter's type.
 *
 * The standard's own shapes, written afresh: a widened sum and a narrowed one passed by
 * name; a narrow value given to a class with two constructors callable with one
 * argument; an int constant passed where the parameter is a 64-bit integer, which a new
 * overload elsewhere could take over; an unqualified call inside the class, though only
 * the class's members can answer it; a qualified call whose two overloads differ at the
 * position; and a member template, whose template parameter is never the same type as
 * another overload's.
 *
 * Then: a constructor template callable with one argument beside a constructor, which
 * denies the constructor exception; an inherited constructor beside another inherited one
 * callable with one argument; an implicit converting constructor at a call, given an
 * unsigned value, which is no wider version of its signed parameter; a library
 * function; a free operator; a fixed enumeration of a narrow type; a braced argument,
 * which takes its call's regime (the fidelity review's amendment 5); a call through a
 * reference to function, which the letter does not count as through a pointer (R352-D8);
 * and a member-only operator -- a subscript and an assignment a class declares -- and a
 * constructor, none of which the letter lists as non-extensible (R352-D2).
 */
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace corpus
{
    void widen(std::int64_t value);
    void narrow(std::int32_t value);

    struct Twice
    {
        explicit Twice(std::int32_t value);
        explicit Twice(std::int64_t value);
    };

    struct Setter
    {
        void set(std::size_t index, std::int32_t value);
        void set(std::int64_t index, double value);
        void inside();
    };

    struct Chooser
    {
        template<typename T>
        void pick(T index, std::int32_t value);

        template<typename U>
        void pick(U index, double value);
    };

    struct Templated
    {
        explicit Templated(std::int64_t value);

        template<typename T>
        Templated(T first, T second);

        template<typename T>
        explicit Templated(const T* source);
    };

    struct Base
    {
        explicit Base(std::int64_t value);
        explicit Base(const char* name);
    };

    struct Derived : Base //@ R415
    {
        using Base::Base;
    };

    struct Wrapper
    {
        Wrapper(std::int64_t value); //@ R419
    };

    struct Vector
    {
        float x;
        float y;
    };

    Vector operator*(const Vector& left, float scale);

    struct Indexed
    {
        std::int32_t& operator[](std::size_t index);
        Indexed&      operator=(std::int64_t value);
    };

    struct Pair
    {
        Pair(float first, float second);
    };

    enum Small : std::uint8_t //@ R395
    {
        small_first
    };

    void accept(Wrapper value);
    void accept_small(std::int32_t value);

    void Setter::inside()
    {
        set(42U, 1); //@ R352
    }

    void arguments(std::int16_t s16, std::int32_t s32, std::int64_t s64, std::uint32_t u32, Setter& setter,
                   Chooser& chooser, std::uint8_t* buffer, const Vector& vector, Indexed& indexed,
                   Small small)
    {
        void (&by_reference)(std::int64_t) = widen;

        widen(s32 + s32);                 //@ R352
        narrow(s32 + s64);                //@ R352
        const Twice twice{ s16 };         //@ R352
        widen(2);                         //@ R352
        setter.set(42, 1);                //@ R352
        chooser.pick<std::uint64_t>(42U, 1); //@ R352
        const Templated templated(s32);   //@ R352
        const Derived derived{ s32 };     //@ R352
        accept(u32);                      //@ R352
        std::memcpy(buffer, buffer + 4, 4U); //@ R352 R467 R303
        const Vector scaled = vector * 2; //@ R352 R302
        accept_small(small);              //@ R352
        widen({ 1 });                     //@ R352
        by_reference(2);                  //@ R352
        indexed[0U] = 1;                  //@ R352
        indexed     = s32;                //@ R352
        const Pair pair(0, 1);            //@ R352 R352

        static_cast<void>(twice);
        static_cast<void>(templated);
        static_cast<void>(derived);
        static_cast<void>(scaled);
        static_cast<void>(pair);
    }
} // namespace corpus
