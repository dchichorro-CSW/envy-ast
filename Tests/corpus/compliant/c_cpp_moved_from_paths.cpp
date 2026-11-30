/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_moved_from_paths.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.6.3 (R475).
********************************************************************************
*/

/*
 * R475 compliant — MISRA C++:2023 Rule 28.6.3, followed along the paths of a
 * function body rather than down one block as a straight line.
 *
 * A move on any path counts, whatever the path's feasibility -- but a path has to
 * exist. Each function below moves from an object and uses it again, and no path
 * runs from the move to the use:
 *
 *   - the branch that moves leaves the function -- by a return, a throw or a call
 *     to a function declared not to return -- before control reaches the use;
 *   - the move and the use, or several moves, sit in branches of which only one
 *     runs: an if and its else, an if / else if / else chain, the clauses of a
 *     switch that each end in a break;
 *   - the use is in the condition that decides whether the move happens, so it is
 *     evaluated first.
 *
 * Until 2026-10-17 a block was read as a straight line and all of these were
 * reported, the three-way chain as one expression moving the object three times.
 */
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>

namespace corpus
{
void take(std::string&& text);
void look(std::string const& text);
bool ready();
[[noreturn]] void halt();

void returns_after_the_move(std::string given)
{
    if (ready())
    {
        take(std::move(given));
        return;
    }

    look(given);
}

void throws_after_the_move(std::string given)
{
    if (ready())
    {
        take(std::move(given));
        throw std::runtime_error("stopped");
    }

    look(given);
}

void halts_after_the_move(std::string given)
{
    if (ready())
    {
        take(std::move(given));
        halt();
    }

    look(given);
}

void moved_in_one_branch_read_in_the_other(std::string given)
{
    if (ready())
    {
        take(std::move(given));
    }
    else
    {
        look(given);
    }
}

void one_move_per_branch(std::string given)
{
    if (ready())
    {
        take(std::move(given));
    }
    else if (ready())
    {
        take(std::move(given));
    }
    else
    {
        take(std::move(given));
    }
}

void one_move_per_clause(std::string given, std::int32_t which)
{
    switch (which)
    {
    case 1:
        take(std::move(given));
        break;
    case 2:
        look(given);
        break;
    default:
        take(std::move(given));
        break;
    }
}

void tested_before_the_move(std::string given)
{
    if (!given.empty())
    {
        take(std::move(given));
    }
}

void tested_in_a_switch_before_the_move(std::string given)
{
    switch (given.size())
    {
    case 0U:
        break;
    default:
        take(std::move(given));
        break;
    }
}

void read_and_then_moved_in_one_branch(std::string given)
{
    if (ready())
    {
        look(given);
        take(std::move(given));
    }
}
} // namespace corpus
