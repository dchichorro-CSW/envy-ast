/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_stream_paths.cpp
* Description: Compliant case for MISRA C++:2023 Rule 30.0.2 (R478).
********************************************************************************
*/

/*
 * R478 compliant — MISRA C++:2023 Rule 30.0.2 along paths that all reposition: both arms
 * of an if, every case of a switch, a handler and the path through its try block, and
 * a project macro wrapping a seek in do { } while ( 0 ). The standard streams are not
 * file streams; an input file stream and an output file stream on one file are two
 * buffers, which is not this rule's question; a handler no path reaches is never read;
 * and two operations on one stream that are arguments of one call, which the language
 * does not order, are passed over.
 */
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>

#define CORPUS_REWIND(stream) do { static_cast<void>((stream).seekg(0)); } while (false)   //@ R436

namespace corpus
{
void both_arms(bool first, std::int32_t value)
{
    std::fstream f{ "arms.txt" };
    std::int32_t back = 0;
    f << value;
    if (first)
    {
        static_cast<void>(f.seekg(0));
    }
    else
    {
        static_cast<void>(f.seekg(1));
    }
    f >> back;
}

void every_case(std::int32_t which)
{
    std::fstream f{ "cases.txt" };
    std::int32_t back = 0;
    f << which;
    switch (which)
    {
    case 0:
        static_cast<void>(f.seekg(0));
        break;
    default:
        static_cast<void>(f.seekg(4));
        break;
    }
    f >> back;
}

void handler_and_try(std::int32_t value)
{
    std::fstream f{ "handled.txt" };
    std::int32_t back = 0;
    try
    {
        f << value;
        if (value < 0)
        {
            throw std::invalid_argument("negative");
        }
        static_cast<void>(f.seekg(0));
    }
    catch (...)
    {
        static_cast<void>(f.seekg(0));
    }
    f >> back;
}

void through_macro(std::int32_t value)
{
    std::fstream f{ "macro.txt" };
    std::int32_t back = 0;
    f << value;
    CORPUS_REWIND(f);
    f >> back;
}

void other_streams()
{
    std::int32_t value = 0;
    std::cin >> value;
    std::cout << value;
    std::ifstream in{ "pair.txt" };
    std::ofstream out{ "pair.txt" };
    in >> value;
    out << value;
}

void unreachable_handler()
{
    std::fstream f{ "never.txt" };
    std::int32_t back = 0;
    return;
    try
    {
        static_cast<void>(f.tellg());   //@ R300
    }
    catch (...)
    {
        f << 1;
        f >> back;
    }
}

bool both_good(bool first, bool second);

bool call_arguments()
{
    std::fstream f{ "arguments.txt" };
    std::int32_t value = 0;
    return both_good((f >> value).good(), (f << 1).good());
}
} // namespace corpus
