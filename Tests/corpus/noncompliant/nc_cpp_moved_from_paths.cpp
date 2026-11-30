/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_moved_from_paths.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.6.3 (R475).
********************************************************************************
*/

/*
 * R475 non-compliant — MISRA C++:2023 Rule 28.6.3 across the statements of a
 * function body. A move on any path counts, whatever the path's feasibility, so a
 * branch that may move the object leaves it potentially moved from where the paths
 * meet again:
 *
 *   - a move under an if, read after it;
 *   - a move in one clause of a switch that falls through into a clause reading it;
 *   - a move inside a try block, read by its handler, which any point of the block
 *     may reach;
 *   - a move inside a nested block, read after the block;
 *   - a move in a loop that breaks out, read after the loop.
 *
 * Each was passed over until 2026-10-17, when a block was read on its own and a use
 * in another block from the move was not looked for.
 */
#include <cstdint>
#include <string>
#include <utility>

namespace corpus
{
void take(std::string&& text);
void look(std::string const& text);
bool ready();

void moved_under_an_if(std::string given)
{
    if (ready())
    {
        take(std::move(given));
    }

    look(given);                                //@ R475
}

void moved_in_a_clause_that_falls_through(std::string given, std::int32_t which)
{
    switch (which)
    {
    case 1:
        take(std::move(given));
        [[fallthrough]];
    case 2:
        look(given);                            //@ R475
        break;
    default:
        break;
    }
}

void moved_in_a_try_block(std::string given)
{
    try
    {
        take(std::move(given));
    }
    catch (...)
    {
        look(given);                            //@ R475
    }
}

void moved_in_a_nested_block(std::string given)
{
    {
        take(std::move(given));
    }

    look(given);                                //@ R475
}

void moved_before_breaking_out(std::string given)
{
    while (ready())
    {
        if (ready())
        {
            take(std::move(given));
            break;
        }
    }

    look(given);                                //@ R475
}
} // namespace corpus
