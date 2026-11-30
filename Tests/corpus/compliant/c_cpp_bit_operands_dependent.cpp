/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_bit_operands_dependent.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.4 (R350).
********************************************************************************
*/

//@std c++20
/*
 * R350 compliant — MISRA C++:2023 Rule 7.0.4 and a template's pattern. Where an
 * operand's type depends on a template parameter the operand may be a class, and the
 * operator an overload: 'in >> value' over a dependent stream is extraction in every
 * instantiation, but Clang can only write the pattern as a shift until it knows, and
 * until 2026-10-18 the pattern was asked as one — "the shift count of this operator
 * has type 'std::int32_t', which is signed". The same for a class of the project's
 * with an inserter, a chain of insertions, and a template nothing instantiates. Nor
 * can a shift be judged whose operand's value depends on a parameter: 'value << N'
 * was read as a count that is not a constant, and 'N << 2' as a left operand outside
 * the exception, where every instantiation is in range.
 *
 * C++20, so that every template here is read whether or not it is instantiated: on the
 * Microsoft target C++17 delays parsing them, and a template with no body to read would
 * pass here for that reason alone.
 */
#include <cstdint>
#include <sstream>

namespace corpus
{
class Sink
{
public:
    Sink& operator<<(std::int32_t value);

private:
    std::int32_t last = 0;
};

template <typename Stream>
std::int32_t read_one(Stream& in)
{
    std::int32_t value = 0;
    in >> value;
    return value;
}

template <typename Stream>
void write_one(Stream& out, std::int32_t value)
{
    out << value;
}

template <typename Stream>
void write_line(Stream& out, std::int32_t first, std::int32_t second)
{
    out << first << second << '\n';
}

template <typename Stream>
void never_instantiated(Stream& out, std::int32_t value)
{
    out << value;
}

template <std::int32_t N>
std::uint32_t scaled(std::uint32_t value)
{
    return value << N;
}

template <std::int32_t N>
std::int32_t low_bit()
{
    return N << 2;
}

std::int32_t drive()
{
    std::stringstream stream;
    Sink              sink;

    write_one(stream, 3);
    write_line(stream, 1, 2);
    write_one(sink, 4);

    return read_one(stream) + low_bit<1>() + static_cast<std::int32_t>(scaled<3>(1U));
}
} // namespace corpus
