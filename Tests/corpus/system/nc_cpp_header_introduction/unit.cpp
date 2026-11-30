/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: unit.cpp
* Description: Source file of the whole-program case nc_cpp_header_introduction.
********************************************************************************
*/

#include "header.hpp"

namespace corpus
{
    std::int32_t declared_here = 0; //@ R340   a redeclaration — 6.5.1 does not apply

    std::int32_t hidden_object = 0; //@ R337 R340

    namespace
    {
        // Internal linkage — outside the rule, and the compliant answer to it.
        std::int32_t const step = 2;

        std::int32_t scale(std::int32_t given) //@ R307
        {
            return given * step;
        }
    } // namespace

    void published()
    {
        hidden_object = declared_here;
    }

    void unpublished() //@ R337
    {
        hidden_object = 0;
    }
} // namespace corpus

int main() //@ R429   compliant for 6.5.1 — the standard puts main outside it
{
    corpus::published();
    corpus::unpublished();

    return 0;
}
