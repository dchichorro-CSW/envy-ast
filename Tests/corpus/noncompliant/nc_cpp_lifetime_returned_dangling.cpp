/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lifetime_returned_dangling.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) non-compliant: a return that hands the caller a way to reach an object
// the return itself ends -- an object of the function's own frame, or a temporary of the
// return statement. The standard's own example under Rule 6.8.2 comes first: a local
// pointer given the address of a local and then returned, which that rule does not report
// and says this one covers. The same through a by-value parameter, a local reference and
// a local view; then the returns the compiler's own warnings describe -- a view, a
// pointer into a buffer, a reference to what a library function hands back -- none of
// which is Rule 6.8.2's syntax. The last five functions ARE that syntax, so R341 leaves
// every one of them to R342, which reports all five: a conditional choosing between two
// locals, a local cast to a reference and the address of a local cast -- R342's gap until
// 2026-10-22 -- and the two it always reached. None of the five is reported twice.
#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace corpus
{
    std::string make_text();

    std::int32_t* through_a_pointer_variable()
    {
        std::int32_t  number  = 42;
        std::int32_t* pointer = &number;

        return pointer; //@ R341
    }

    std::int32_t* parameter_through_a_pointer_variable(std::int32_t given)
    {
        std::int32_t* pointer = &given;

        return pointer; //@ R341
    }

    std::int32_t& through_a_reference_variable()
    {
        std::int32_t  number    = 1;
        std::int32_t& reference = number;

        return reference; //@ R341
    }

    std::string_view through_a_view_variable()
    {
        std::string      text = "abc";
        std::string_view view = text;

        return view; //@ R341
    }

    std::string_view view_of_a_temporary()
    {
        return std::string("abc"); //@ R341
    }

    const std::int32_t& larger_of_two_temporaries()
    {
        return std::max(1, 2); //@ R341
    }

    const std::string& reference_to_a_temporary()
    {
        return make_text(); //@ R341
    }

    std::string_view view_of_a_local()
    {
        std::string text = "abc";

        return text; //@ R341
    }

    const char* pointer_into_a_local()
    {
        std::string text = "abc";

        return text.c_str(); //@ R341
    }

    const char* pointer_into_a_temporary()
    {
        return make_text().c_str(); //@ R341
    }

    std::int32_t* pointer_into_a_local_vector()
    {
        std::vector<std::int32_t> numbers{ 1 };

        return numbers.data(); //@ R341
    }

    std::string_view view_of_a_parameter(std::string text)
    {
        return text; //@ R341
    }

    std::int32_t& one_of_two_locals(bool first)
    {
        std::int32_t one = 1;
        std::int32_t two = 2;

        return first ? one : two; //@ R342
    }

    std::int32_t&& local_cast_to_an_rvalue_reference()
    {
        std::int32_t number = 0;

        return static_cast<std::int32_t&&>(number); //@ R342
    }

    std::int32_t* address_of_a_local_cast()
    {
        std::int32_t number = 0;

        return static_cast<std::int32_t*>(&number); //@ R342
    }

    std::int32_t* address_of_a_local()
    {
        std::int32_t number = 99;

        return &number; //@ R342
    }

    std::int32_t& local_under_a_reference_return()
    {
        std::int32_t number = 99;

        return number; //@ R342
    }
} // namespace corpus
