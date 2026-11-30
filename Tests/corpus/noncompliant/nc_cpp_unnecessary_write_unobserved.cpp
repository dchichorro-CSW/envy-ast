/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnecessary_write_unobserved.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 non-compliant — MISRA C++:2023 Rule 0.1.1, values nothing observes before the
 * object ends: the last write to a local after its last use; the last step of a cursor;
 * a pointer cleared after its last use; a chain of updates that only ever feed the object
 * itself, every link reported; a counter that is only incremented; the dead half of a
 * swap; a write before a call that never returns and may throw, which unwinds the
 * function and destroys the object; a member written after the last read;
 * and a write a project's own macro makes, reported where the macro is used.
 */
#include <cstddef>
#include <cstdint>

#define RESET_TO_ZERO(object) ((object) = 0) //@ R436

namespace corpus
{
struct Item
{
    std::int32_t value;
};

struct Corner
{
    std::int32_t x;
    std::int32_t y;
};

std::int32_t produce(std::int32_t seed);
std::uint32_t produce_bits(std::int32_t seed);
void consume(std::int32_t value);
std::size_t write_part(char* at, std::size_t room);
const Item* find_item(std::int32_t key);
[[noreturn]] void give_up();

void last_write_after_use()
{
    std::int32_t total = produce(1);
    consume(total);
    total = 3; //@ R302
}

void cursor(char* buffer, std::size_t room)
{
    char* at = buffer;
    at += write_part(at, room);
    at += write_part(at, room); //@ R302
}

void pointer_cleared(std::int32_t key)
{
    const Item* item = find_item(key);
    consume(item->value);
    item = nullptr; //@ R302
}

void updates_feed_themselves()
{
    std::uint32_t mixed = produce_bits(2); //@ R302
    mixed ^= mixed >> 3U;                  //@ R302
    mixed = mixed + 1U;                    //@ R302
}

void counted_never_read(std::int32_t limit)
{
    std::int32_t seen = 0; //@ R302

    for (std::int32_t index = 0; index < limit; ++index)
    {
        ++seen; //@ R302
    }
}

std::int32_t swap_halves(std::int32_t left, std::int32_t right)
{
    std::int32_t spare = 0;
    spare = left, left = right, right = spare; //@ R302 R302 R378 R378
    return left;
}

void before_giving_up(std::int32_t code)
{
    std::int32_t saved = code;
    consume(saved);
    saved = 0; //@ R302
    give_up();
}

void member_after_read()
{
    Corner corner{};
    consume(corner.x);
    corner.y = 2; //@ R302
}

void through_a_macro()
{
    std::int32_t state = produce(4);
    consume(state);
    RESET_TO_ZERO(state); //@ R302
}
} // namespace corpus
