/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_union_active.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) compliant: union reads that reach a live object. The member read is
// the one whose lifetime the block began last, or one its initializer list began; or the
// bytes read hold an object of the type read even though another member was written --
// two members of one type, a signed and an unsigned integer of one width, a structure
// whose first member is the scalar written, the common initial sequence of two
// structures, two members of one structure type, two enumerations of one underlying
// type at the start of two structures, and members a structure inherits from a base,
// which lie where the base does. A read in a statement is judged by what
// was active before that statement's own write -- Rule 8.18.1 reports the copy from one
// member to another, not this rule. An address taken, or a union reached through a pointer
// or a reference, leaves what is active unknown, so nothing is claimed.
#include <cstdint>

namespace corpus
{
    union Word //@ R407
    {
        std::int32_t  whole;
        std::uint16_t halves[2];
    };

    union Same //@ R407
    {
        float sample;
        float ratio;
    };

    union Signedness //@ R407
    {
        std::int32_t  signed_value;
        std::uint32_t unsigned_value;
    };

    struct Header
    {
        std::int32_t tag;
        std::int32_t length;
    };

    struct Footer
    {
        std::int32_t tag;
        float        weight;
    };

    union Frame //@ R407
    {
        std::int32_t tag;
        Header       header;
        Footer       footer;
    };

    union Pair //@ R407
    {
        Header first;
        Header second;
    };

    union Widths //@ R407
    {
        std::int16_t narrow;
        std::int32_t wide;
    };

    enum class Kind : std::int32_t
    {
        plain,
        tagged
    };

    enum class Mode : std::int32_t
    {
        quiet,
        loud
    };

    struct KindFirst
    {
        Kind         kind;
        std::int32_t count;
    };

    struct ModeFirst
    {
        Mode  mode;
        float level;
    };

    union Leading //@ R407
    {
        KindFirst by_kind;
        ModeFirst by_mode;
    };

    struct Ping : Header
    {
    };

    struct Pong : Header
    {
    };

    union Message //@ R407
    {
        Ping ping;
        Pong pong;
    };

    union Mixed //@ R407
    {
        Ping   ping;
        Footer footer;
    };

    void touch(Word* word);

    std::int32_t written_and_read_the_same()
    {
        Word word;

        word.whole = 42;

        return word.whole;
    }

    std::int32_t initialized_and_read_the_first()
    {
        Word word = { 7 };

        return word.whole;
    }

    std::uint16_t element_written_then_read()
    {
        Word word;

        word.halves[0] = 1U;
        word.halves[1] = 2U;

        return word.halves[1];
    }

    float members_of_one_type()
    {
        Same same;

        same.sample = 0.5F;

        return same.ratio;
    }

    std::uint32_t members_of_one_width()
    {
        Signedness value;

        value.signed_value = -1;

        return value.unsigned_value;
    }

    std::int32_t scalar_read_as_a_leading_member()
    {
        Frame frame;

        frame.tag = 3;

        return frame.header.tag;
    }

    std::int32_t common_initial_sequence()
    {
        Frame frame;

        frame.header.tag    = 1;
        frame.header.length = 2;

        return frame.footer.tag;
    }

    std::int32_t members_of_one_structure_type()
    {
        Pair pair;

        pair.first.tag    = 4;
        pair.first.length = 5;

        return pair.second.length;
    }

    std::int32_t read_before_the_statement_writes()
    {
        Signedness value = { 9 };

        value.signed_value = static_cast<std::int32_t>(value.signed_value + 1);

        return value.signed_value;
    }

    std::int32_t copied_from_the_active_member()
    {
        Widths widths = { 0 };

        widths.wide = widths.narrow; //@ R376 R352

        return widths.wide;
    }

    std::uint16_t address_taken()
    {
        Word word;

        word.whole = 1;
        touch(&word);

        return word.halves[0];
    }

    std::uint16_t through_a_reference(Word& word)
    {
        word.whole = 1;

        return word.halves[0];
    }

    std::uint16_t through_a_pointer(Word* word)
    {
        word->whole = 1;

        return word->halves[0];
    }

    Mode enumerations_of_one_underlying_type()
    {
        Leading leading;

        leading.by_kind.kind = Kind::tagged;

        return leading.by_mode.mode;
    }

    std::int32_t inherited_members_of_two_structures()
    {
        Message message;

        message.ping.tag = 1;

        return message.pong.tag;
    }

    std::int32_t inherited_member_read_through_its_own_structure()
    {
        Message message;

        message.ping.length = 2;

        return message.ping.tag;
    }

    std::int32_t inherited_member_against_a_plain_structure()
    {
        Mixed mixed;

        mixed.ping.tag = 1;

        return mixed.footer.tag;
    }

    std::int32_t plain_structure_against_an_inherited_member()
    {
        Mixed mixed;

        mixed.footer.tag = 1;

        return mixed.ping.tag;
    }
} // namespace corpus
