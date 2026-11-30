/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_numeric_guards.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

/*
 * R352 (C++ 7.0.6) compliant: shapes the rule's definitions leave out, each a guard
 * against a false positive.
 *
 * An explicit conversion, the braced functional cast included, is no implicit one; an
 * argument inside sizeof or decltype is never passed (R352's unevaluated operands); a
 * class source converted by its own conversion function is a class, not a numeric value;
 * a template instantiated only with matching types converts nothing; a range-based for's
 * variable widening its element, which is read as named (R352-D6); a default argument
 * judged where it is written, by the ordinary clauses, where a constant that fits is
 * compliant (R352-D4); what a new-expression initializes with, which is no variable
 * (R352-D7); and a constructor's member initializer, a compound assignment -- Rule
 * 7.0.5's, not this rule's -- and a copy constructor, which takes a reference.
 *
 * A class converted implicitly by its own conversion function to a narrow numeric type
 * is a class source still: the walk to the source ends at the conversion, so widening
 * what the function gives back is not read as widening a call (the design's second
 * guard). And MSVC's __noop, a builtin no declaration was ever written for and whose
 * arguments are never evaluated -- what MFC's TRACE and ATL's ATLTRACE expand to in a
 * release build, and a project's own macro here -- passes nothing through its ellipsis.
 */
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace corpus
{
    struct Level
    {
        explicit operator std::int32_t() const;
    };

    struct Byte
    {
        operator std::uint8_t() const; //@ R419
    };

#define CORPUS_TRACE __noop

    struct Pair
    {
        std::int32_t first;
        std::int64_t second;
    };

    std::int32_t take_byte(std::uint8_t value);

    template<typename T>
    T copy_of(T value)
    {
        return value;
    }

    std::size_t counted(std::size_t limit = 0U);

    struct Counter
    {
        explicit Counter(std::int64_t start) : value(start)
        {
        }

        std::int64_t value;
    };

    std::int64_t implicit_class_source(const Byte& byte, std::uint8_t u8, float f32,
                                       std::int16_t s16)
    {
        const std::int64_t widened = byte;

        static_cast<void>(__noop(u8, f32));
        static_cast<void>(CORPUS_TRACE("%d", s16));

        return widened;
    }

    std::int64_t guards(std::int32_t s32, std::uint8_t u8, const Level& level,
                        const std::vector<std::int32_t>& values, std::uint32_t total)
    {
        const std::int64_t braced    = std::int64_t{ s32 + 1 };
        const std::int64_t converted = static_cast<std::int64_t>(s32 + 1);
        const std::size_t  width     = sizeof(take_byte(s32));

        using Result = decltype(take_byte(s32));

        const Result       result = 0;
        const std::int32_t levels = static_cast<std::int32_t>(level);
        const std::uint8_t same   = copy_of(u8);
        std::int64_t       sum    = 0;

        for (const std::int64_t value : values)
        {
            sum += value;
        }

        total += u8;

        const std::unique_ptr<std::int64_t> allocated(new std::int64_t(s32 + 1)); //@ R456 R465
        const std::unique_ptr<Pair>         pair(new Pair{ 1, s32 + s32 });  //@ R456 R465
        const Counter                       counter(s32);
        const Counter                       copied(counter);

        return braced + converted + static_cast<std::int64_t>(width) + result + levels +
               static_cast<std::int64_t>(same) +
               sum + static_cast<std::int64_t>(total) + *allocated + pair->second +
               copied.value + static_cast<std::int64_t>(counted());
    }
} // namespace corpus
