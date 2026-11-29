/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lifetime_union_member.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) non-compliant: a union a block owns, written through one member and
// then read through another whose bytes hold no object of the type read -- the member
// read has not begun its lifetime. The standard's own shape comes first, an int32_t
// written and two halves read; then an initializer list that makes the first member
// active, a read past the common initial sequence of two structures, a union passed by
// value, a read through compound assignment, and a read inside a branch that runs after
// the write. Then an enumeration read where an integer lives, a floating value read where
// an enumeration lives, an enumeration read where a floating value lives -- neither type
// may reach an object of the other, an enumeration and its underlying type included --
// and a member a structure inherits, read through another structure where the bytes
// hold an integer and the read is of a floating value.
#include <cstdint>

namespace corpus
{
    union Word //@ R407
    {
        std::int32_t  whole;
        std::uint16_t halves[2];
    };

    struct Tagged
    {
        std::int32_t tag;
        float        ratio;
    };

    struct Counted
    {
        std::int32_t tag;
        std::int32_t count;
    };

    union Record //@ R407
    {
        Tagged  tagged;
        Counted counted;
    };

    enum class Colour : std::int32_t
    {
        red,
        green
    };

    enum class Size : std::int16_t
    {
        small,
        large
    };

    union Coded //@ R407
    {
        std::int32_t number;
        Colour       colour;
    };

    union Measured //@ R407
    {
        Colour colour;
        float  ratio;
        Size   size;
    };

    struct Header
    {
        std::int32_t tag;
        std::int32_t length;
    };

    struct Ping : Header
    {
    };

    union Framed //@ R407
    {
        Ping   ping;
        Tagged tagged;
    };

    std::uint16_t written_whole_read_half()
    {
        Word word;

        word.whole = 42;

        return word.halves[0]; //@ R341
    }

    std::uint16_t initialized_whole_read_half()
    {
        Word word = { 7 };

        return word.halves[1]; //@ R341
    }

    std::int32_t past_the_common_sequence()
    {
        Record record;

        record.tagged.tag   = 1;
        record.tagged.ratio = 0.5F;

        return record.counted.count; //@ R341
    }

    std::uint16_t parameter_written_then_read(Word word)
    {
        word.whole = 9;

        return word.halves[0]; //@ R341
    }

    std::uint16_t read_through_compound_assignment()
    {
        Word word;

        word.whole = 3;
        word.halves[0] += 1U; //@ R341

        return 0U;
    }

    std::uint16_t read_in_a_later_branch(bool wanted)
    {
        Word word;

        word.whole = 5;

        if (wanted)
        {
            return word.halves[1]; //@ R341
        }

        return 0U;
    }

    Colour enumeration_read_where_an_integer_lives()
    {
        Coded coded;

        coded.number = 1;

        return coded.colour; //@ R341
    }

    float floating_read_where_an_enumeration_lives()
    {
        Measured measured;

        measured.colour = Colour::red;

        return measured.ratio; //@ R341
    }

    Size enumeration_read_where_a_floating_value_lives()
    {
        Measured measured;

        measured.ratio = 0.5F;

        return measured.size; //@ R341
    }

    float inherited_integer_read_as_floating()
    {
        Framed framed;

        framed.ping.tag    = 1;
        framed.ping.length = 2;

        return framed.tagged.ratio; //@ R341
    }
} // namespace corpus
