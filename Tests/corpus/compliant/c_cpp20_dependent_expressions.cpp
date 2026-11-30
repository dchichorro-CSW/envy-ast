/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp20_dependent_expressions.cpp
* Description: Compliant C++ case: C++20 dependent expressions.
********************************************************************************
*/

//@std c++23
/* Compliant, and the reason it exists is the crash it would have caught.
   Every C++ fixture before this one was compiled at C++17, where <compare> and
   <concepts> do not exist — so nothing in the corpus ever handed a detector a
   *value-dependent* expression, and eleven of them asked Clang to constant-fold
   one. Clang's EvaluateAs* family requires that the expression not be dependent
   and dereferences null when it is, so the whole analyser went down: exit 5, no
   findings, no message. Every real C++20 program reaches it.

   Two other shapes are here for the same reason. A lambda that captures 'this'
   inside a class template leaves an expression with no type at all, and asking a
   null QualType a question crashes the same way; and a defaulted operator<=>
   has an exception specification Clang has not worked out.

   Nothing here should be reported. What is being tested is that the analyser
   survives it. */
#include <compare>
#include <concepts>
#include <cstdint>

namespace corpus
{
    template<typename T>
    concept Small = sizeof(T) <= 8U;

    // A non-type template parameter used in a constant expression: the operands are
    // dependent until the template is instantiated.
    template<std::int32_t N>
    struct Buffer
    {
        static_assert((N > 0) && (N < 1024), "bounded");

        std::int32_t cells[N];

        // 'this' inside a class template: the capture's initializer is where the
        // untyped expression appears.
        auto reader()
        {
            return [this]() -> std::int32_t { return cells[0]; };
        }
    };

    struct Ordered
    {
        std::int32_t value;

        auto operator<=>(const Ordered& other) const = default;
    };

    template<Small T>
    T doubled(T given)
    {
        return static_cast<T>(given + given);
    }

    bool compare(const Ordered& left, const Ordered& right)
    {
        Buffer<8> held{ { 0, 0, 0, 0, 0, 0, 0, 0 } };

        return (left < right) && (doubled(held.reader()()) == 0);
    }
} // namespace corpus
