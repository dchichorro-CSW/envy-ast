/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_stream_project_in_std.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 30.0.2 (R478).
********************************************************************************
*/

/*
 * R478 — MISRA C++:2023 Rule 30.0.2, and the project's own code added to namespace std.
 * An operation counts as one of the library's stream operations only where it is
 * declared in namespace std and in a system header: an inserter, an extractor and a
 * manipulator the project writes into namespace std are the project's code, which may
 * reposition the stream -- and here each does before it writes or reads -- so each lets
 * the stream go and none is a switch of direction. A switch through the library's own
 * operators beside them is still reported.
 *
 * The file is non-compliant for Rule 5.10.1 (R318), which reports a name the project
 * declares in namespace std; an operator has no name of that kind.
 */
#include <cstdint>
#include <fstream>
#include <ios>
#include <istream>
#include <ostream>
#include <vector>

namespace std
{
inline ostream& operator<<(ostream& out, const vector<int32_t>& values)
{
    static_cast<void>(out.seekp(0, ios_base::end));
    for (const int32_t value : values)
    {
        static_cast<void>(out << value << ' ');
    }
    return out;
}

inline istream& operator>>(istream& in, vector<int32_t>& values)
{
    int32_t value = 0;
    static_cast<void>(in.seekg(0, ios_base::beg));
    while (static_cast<bool>(in >> value))
    {
        values.push_back(value);
    }
    return in;
}

inline ostream& to_end(ostream& out)   //@ R318
{
    return out.seekp(0, ios_base::end);
}
} // namespace std

namespace corpus
{
void project_inserter()
{
    std::fstream              f{ "inserter.txt" };
    std::vector<std::int32_t> values{ 1, 2 };
    std::int32_t              first = 0;
    f >> first;
    f << values;
}

void project_extractor(std::int32_t value)
{
    std::fstream              f{ "extractor.txt" };
    std::vector<std::int32_t> values;
    f << value;
    f >> values;
}

void project_manipulator()
{
    std::fstream f{ "manipulator.txt" };
    std::int32_t value = 0;
    f >> value;
    f << std::to_end << value;
}

void library_operators()
{
    std::fstream f{ "library.txt" };
    std::int32_t value = 0;
    f >> value;
    f << value;   //@ R478
}
} // namespace corpus
