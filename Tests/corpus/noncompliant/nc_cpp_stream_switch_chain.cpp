/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_stream_switch_chain.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 30.0.2 (R478).
********************************************************************************
*/

/*
 * R478 non-compliant — MISRA C++:2023 Rule 30.0.2 through a chain of the library's
 * operations, each handing back the stream it was given: a chain whose head repositions
 * and whose tail reads leaves the stream reading, so the write after it is reported; two
 * extractions after a write switch once, and only the first is reported; a positioning
 * call then a write and a read in one chain, in the order C++17 gives the operands of
 * an overloaded shift operator; and a read and a write each written as the left
 * operand of && and ||, which are ordered in every standard.
 *
 * A stream the function is given by reference is another function's to reposition, and
 * the guideline's undecidable half: reads_and_writes below is not reported, and pinned
 * here unmarked.
 */
#include <cstdint>
#include <fstream>
#include <string>

namespace corpus
{
void positioned_head()
{
    std::fstream f{ "head.txt" };
    std::string  word{};
    f.seekg(0) >> word;
    f << word;   //@ R478
}

void two_extractions()
{
    std::fstream f{ "pair.txt" };
    std::int32_t first  = 0;
    std::int32_t second = 0;
    f << 1;
    f >> first >> second;   //@ R478
}

void ordered_chain()
{
    std::fstream f{ "chain.txt" };
    std::int32_t value = 0;
    static_cast<void>(f.seekg(0));
    f << 1 << (f >> value, value);   //@ R478 R478 R378
}

bool logical_operands()
{
    std::fstream f{ "logical.txt" };
    std::int32_t value = 0;
    const bool   read  = static_cast<bool>(f >> value) && (value > 0);
    return read || static_cast<bool>(f << value);   //@ R478 R375
}

void reads_and_writes(std::fstream& f)
{
    std::int32_t value = 0;
    f << 1;
    f >> value;
}
} // namespace corpus
