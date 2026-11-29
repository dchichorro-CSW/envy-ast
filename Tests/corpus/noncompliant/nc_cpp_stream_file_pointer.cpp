/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_stream_file_pointer.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 30.0.2 (R478).
********************************************************************************
*/

/*
 * R478 — MISRA C++:2023 Rule 30.0.2 and a stream built over a C stream, the Microsoft
 * library's extension. The buffer then works through the FILE's own position, which the
 * C library's fflush after an output -- the guideline's note -- and fseek position, so a
 * read after either is compliant. The detector tracks only a stream made from a file
 * name or by default, and passes this one over: no R478 below. Every <cstdio> call is
 * Rule 30.0.1's.
 */
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <string>

namespace corpus
{
void flushed_beneath(std::FILE* file)
{
    std::fstream f{ file };
    std::string  line{};
    f << "line\n";
    static_cast<void>(std::fflush(file));   //@ R477
    static_cast<void>(std::getline(f, line));
}

void sought_beneath(std::FILE* file)
{
    std::fstream f{ file };
    std::int32_t value = 0;
    f >> value;
    static_cast<void>(std::fseek(file, 0, SEEK_SET));   //@ R477 R352
    f << value;
}
} // namespace corpus
