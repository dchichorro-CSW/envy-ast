/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_stream_switch_cpp14.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 30.0.2 (R478).
********************************************************************************
*/

//@std c++14
/*
 * R478 — MISRA C++:2023 Rule 30.0.2 before C++17, which orders neither the operands of
 * an overloaded shift operator nor an object before a call's arguments. Where two
 * operations on one stream that change its direction meet there, either order may run,
 * and the stream is let go rather than read in the order the graph happens to give: the
 * chain below is unmarked. The same operations in separate statements are ordered in
 * every standard, and reported.
 */
#include <cstdint>
#include <fstream>

namespace corpus
{
void unordered_chain()
{
    std::fstream f{ "chain.txt" };
    std::int32_t value = 0;
    static_cast<void>(f.seekg(0));
    f << 1 << (f >> value, value);   //@ R378
}

void separate_statements()
{
    std::fstream f{ "statements.txt" };
    std::int32_t value = 0;
    f << 1;
    f >> value;   //@ R478
}
} // namespace corpus
