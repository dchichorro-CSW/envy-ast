/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_stream_one_way.cpp
* Description: Compliant case for MISRA C++:2023 Rule 30.0.2 (R478).
********************************************************************************
*/

/*
 * R478 compliant — MISRA C++:2023 Rule 30.0.2, file streams used in one direction: only
 * written, through insertions and members; only read; and read with queries between the
 * reads, then repositioned before a write.
 */
#include <cstdint>
#include <fstream>
#include <string>

namespace corpus
{
void write_only(const char* text, std::int32_t value)
{
    std::fstream f{ "written.txt" };
    f << value << ' ' << text;
    static_cast<void>(f.put('\n'));
    static_cast<void>(f.write(text, 1));
    static_cast<void>(f.flush());
}

std::int32_t read_only()
{
    std::fstream f{ "read.txt" };
    std::int32_t value = 0;
    std::string  line{};
    f >> value;
    static_cast<void>(std::getline(f, line));
    return value + static_cast<std::int32_t>(line.size());
}

void queries_then_seek()
{
    std::fstream f{ "queried.txt" };
    std::int32_t value = 0;
    f >> value;
    const bool usable = f.good() && !f.eof() && f.is_open();
    f.clear();
    static_cast<void>(f.gcount());
    f >> value;
    static_cast<void>(f.seekp(0));
    if (usable)
    {
        f << value;
    }
}
} // namespace corpus
