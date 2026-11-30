/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_language_gate.cpp
* Description: Compliant C++ case: language gate.
********************************************************************************
*/

/*
 * Compliant, and the regression test for the language gate rather than for any
 * one rule.
 *
 * These are the constructs once measured here: a class with a constructor and
 * destructor, two operator[] overloads, an ordinary member function, a function
 * template and a namespaced function. Analysed with the MISRA C rule set they
 * produced nine findings and essentially all were wrong — R042 (C Rule 8.4, "an
 * external definition must be preceded by a declaration") fired seven times,
 * because a C++ member function is declared by being in its class, and R057
 * (C Rule 2.7) called a constructor parameter unused when it is used in the
 * member-initialiser list.
 *
 * A C rule may not report on a C++ unit, so this file must produce nothing. If a
 * C rule ID ever appears here, the gate in RuleReporter has been bypassed.
 */
#include <cstdint>
namespace corpus
{
namespace geometry
{
    class Vector
    {
    public:
        explicit Vector(std::int32_t x, std::int32_t y) : first(x), second(y)
        {
        }

        ~Vector() = default;

        std::int32_t& operator[](std::int32_t index)
        {
            return (index == 0) ? first : second;
        }

        const std::int32_t& operator[](std::int32_t index) const
        {
            return (index == 0) ? first : second;
        }

        std::int32_t magnitude_squared() const
        {
            return (first * first) + (second * second);
        }

    private:
        std::int32_t first;
        std::int32_t second;
    };

    template <typename T>
    T larger_of(T left, T right)
    {
        if (left > right)
        {
            return left;
        }

        return right;
    }

    std::int32_t compare(const Vector& left, const Vector& right)
    {
        return larger_of(left.magnitude_squared(), right.magnitude_squared());
    }
} // namespace geometry

} // namespace corpus