/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_moved_round_loop.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.6.3 (R475).
********************************************************************************
*/

/*
 * R475 non-compliant — MISRA C++:2023 Rule 28.6.3 round a loop. An object declared
 * outside a loop and moved inside it is still moved from when the loop goes round,
 * unless something on the way back gives it a value again — so the next pass's move
 * is itself a use of a moved-from object, and so is the next pass's read:
 *
 *   - a for, a while and a do ... while that move on every pass;
 *   - a move followed by a continue, which goes round as surely as the end of the
 *     body does;
 *   - a move under an if, which on any path is a move;
 *   - a read in the loop's own condition, which the next pass evaluates first;
 *   - a for statement's own init-statement, which is declared once, not each pass.
 *
 * All of them were passed over until 2026-10-17, when a block was read as a straight
 * line and the way back to the top of a loop was not followed.
 */
#include <cstdint>
#include <string>
#include <utility>

namespace corpus
{
void take(std::string&& text);
bool more();
bool wanted();

void moved_on_every_for_pass(std::string given)
{
    for (std::int32_t pass = 0; pass < 3; ++pass)
    {
        take(std::move(given));                 //@ R475
    }
}

void moved_on_every_while_pass(std::string given)
{
    while (more())
    {
        take(std::move(given));                 //@ R475
    }
}

void moved_on_every_do_pass(std::string given)
{
    do
    {
        take(std::move(given));                 //@ R475
    } while (more());
}

void moved_then_continued(std::string given)
{
    while (more())
    {
        take(std::move(given));                 //@ R475
        continue;
    }
}

void moved_on_some_passes(std::string given)
{
    for (std::int32_t pass = 0; pass < 3; ++pass)
    {
        if (wanted())
        {
            take(std::move(given));             //@ R475
        }
    }
}

void read_by_the_condition(std::string given)
{
    while (!given.empty())                      //@ R475
    {
        take(std::move(given));                 //@ R475
    }
}

void declared_by_the_init_statement()
{
    for (std::string kept = "once"; more();)    //@ R384
    {
        take(std::move(kept));                  //@ R475
    }
}
} // namespace corpus
