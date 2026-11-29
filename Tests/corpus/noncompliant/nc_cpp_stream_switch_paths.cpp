/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_stream_switch_paths.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 30.0.2 (R478).
********************************************************************************
*/

/*
 * R478 non-compliant — MISRA C++:2023 Rule 30.0.2 along the paths of a function: a
 * switch of direction is reported where every path into the operation carries the other
 * direction as the stream's last one since a positioning call. A loop reading in its
 * condition and writing in its body; a for statement whose increment writes after the
 * condition read; a write, a branch, a loop and a switch that leave the stream alone,
 * then a read; both arms of an if writing before a read; a read as the left operand of
 * && guarding a write; a write and a read inside one try block; and an if with an
 * initializer.
 *
 * Two shapes are not reported and are pinned here unmarked: a seek on one path only,
 * since the paths without it may never run, and a label a goto reaches after a seek --
 * where two paths meet with different answers nothing is known.
 */
#include <cstdint>
#include <fstream>
#include <string>

namespace corpus
{
void loop_condition()
{
    std::fstream f{ "lines.txt" };
    std::string  line{};
    while (std::getline(f, line))
    {
        f << line;   //@ R478
    }
}

void for_increment()
{
    std::fstream f{ "values.txt" };
    std::int32_t value = 0;
    for (; f >> value; f << value)   //@ R478 R384
    {
    }
}

void unrelated_statements(bool more, std::int32_t limit)
{
    std::fstream f{ "data.txt" };
    std::int32_t total = 0;
    f << limit;
    if (more)
    {
        total = limit;
    }
    for (std::int32_t step = 0; step < limit; ++step)
    {
        total += step;
    }
    switch (limit)
    {
    case 1:
        total = 0;
        break;
    default:
        break;
    }
    f >> total;   //@ R478
}

void both_arms(bool first)
{
    std::fstream f{ "arms.txt" };
    std::int32_t value = 0;
    if (first)
    {
        f << 1;
    }
    else
    {
        f << 2;
    }
    f >> value;   //@ R478
}

void guarded_write()
{
    std::fstream f{ "guarded.txt" };
    std::int32_t value = 0;
    if ((f >> value) && (value > 0))
    {
        f << value;   //@ R478
    }
}

void inside_try()
{
    try
    {
        std::fstream f{ "tried.txt" };
        std::int32_t value = 0;
        f << 7;
        f >> value;   //@ R478
    }
    catch (...)
    {
    }
}

void if_initializer()
{
    if (std::fstream f{ "initialised.txt" }; f.is_open())
    {
        std::int32_t value = 0;
        f << 3;
        f >> value;   //@ R478
    }
}

void one_path_only(bool rewind)
{
    std::fstream f{ "maybe.txt" };
    std::int32_t value = 0;
    f << 1;
    if (rewind)
    {
        static_cast<void>(f.seekg(0));
    }
    f >> value;
}

void label_after_seek(bool again)
{
    std::fstream f{ "label.txt" };
    std::int32_t value = 0;
    f << 1;
    if (again)
    {
        static_cast<void>(f.seekg(0));
        goto read_back;   //@ R386
    }
read_back:
    f >> value;
}
} // namespace corpus
