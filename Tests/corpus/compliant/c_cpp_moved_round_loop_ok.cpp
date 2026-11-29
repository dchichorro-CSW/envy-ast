/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_moved_round_loop_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.6.3 (R475).
********************************************************************************
*/

/*
 * R475 compliant — MISRA C++:2023 Rule 28.6.3 round a loop. A move inside a loop
 * body is followed back to the top of the loop, and none of these objects reaches
 * the next pass still moved from:
 *
 *   - it is given a value again on the way round: before the move, after it, or in
 *     the for statement's increment;
 *   - the pass that moves leaves the loop, by a break or a return;
 *   - the object is declared afresh on every pass: in the body, or as the element
 *     of a range-for;
 *   - the loop never goes round: 'do { ... } while ( false )', the statement a
 *     macro expands to.
 *
 * The moves inside a lambda are the lambda's: its body runs when it is called, and
 * the object is read before then.
 */
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace corpus
{
void take(std::string&& text);
void look(std::string const& text);
bool more();

void assigned_before_the_move(std::string given)
{
    while (more())
    {
        given = "next";
        take(std::move(given));
    }
}

void assigned_after_the_move(std::string given)
{
    while (more())
    {
        take(std::move(given));
        given = "again";
    }
}

void assigned_by_the_increment(std::string given)
{
    for (std::int32_t pass = 0; pass < 3; ++pass, given = "again") //@ R384 R378
    {
        take(std::move(given));
    }
}

void leaves_by_a_break(std::string given)
{
    while (more())
    {
        take(std::move(given));
        break;
    }
}

std::string leaves_by_a_return(std::string given)
{
    while (more())
    {
        return std::move(given);
    }

    return std::string();
}

void declared_in_the_body()
{
    while (more())
    {
        std::string local = "fresh";
        take(std::move(local));
    }
}

void each_element_once(std::vector<std::string>& items)
{
    for (std::string& item : items)
    {
        take(std::move(item));
    }
}

#define TAKE_ONCE(text) do { take(std::move(text)); } while (false) //@ R436

void a_macro_block_runs_once(std::string given)
{
    TAKE_ONCE(given);
}

void a_lambda_moves_when_it_is_called(std::string given)
{
    auto later = [&given]() { take(std::move(given)); };

    look(given);
    later();
}
} // namespace corpus
