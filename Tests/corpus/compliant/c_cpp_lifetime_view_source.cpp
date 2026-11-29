/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_view_source.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

//@std c++20
// R341 (C++ 6.8.1) compliant: a pointer, a reference or an iterator taken through a view
// or a span -- data(), front(), back(), begin() -- and returned, or kept past the view's
// own block. A view holds nothing: what such a member hands back points into what the
// view refers to -- the caller's buffer, a global array, a string literal -- never into
// the view's own storage, so nothing has died when the view does. The lifetime analysis
// takes each of these for a loan of the view itself and calls it definite.
#include <cstdint>
#include <span>
#include <string>
#include <string_view>

namespace corpus
{
    std::int32_t g_array[4] = { 1, 2, 3, 4 }; //@ R340 R399

    const char& front_of_a_view_parameter(std::string_view in)
    {
        const char& first = in.front();

        return first;
    }

    std::int32_t* data_of_a_span_over_a_global()
    {
        std::span<std::int32_t> numbers{ g_array };
        std::int32_t*           pointer = numbers.data();

        return pointer;
    }

    const char* data_of_a_view_of_the_callers_string(const std::string& text)
    {
        std::string_view view    = text;
        const char*      pointer = view.data();

        return pointer;
    }

    char data_of_a_view_read_after_its_block(const std::string& text)
    {
        const char* pointer = nullptr;

        {
            std::string_view view = text;

            pointer = view.data(); //@ R302
        }

        return *pointer;
    }

    const char* data_of_a_copied_view(std::string_view in)
    {
        std::string_view copy    = in;
        const char*      pointer = copy.data();

        return pointer;
    }

    char data_of_a_part_read_after_its_block(std::string_view in)
    {
        const char* pointer = nullptr;

        {
            std::string_view inner = in.substr(0U, 2U);

            pointer = inner.data(); //@ R302
        }

        return pointer[0];
    }

    std::int32_t& back_of_a_span_parameter(std::span<std::int32_t> numbers)
    {
        std::int32_t& last = numbers.back();

        return last;
    }

    std::int32_t* front_of_a_span_parameter(std::span<std::int32_t> numbers)
    {
        std::int32_t* first = &numbers.front();

        return first;
    }

    std::int32_t front_of_a_part_read_after_its_block(std::span<std::int32_t> numbers)
    {
        std::int32_t* first = nullptr;

        {
            std::span<std::int32_t> head = numbers.first(1U);

            first = &head.front(); //@ R302
        }

        return *first;
    }

    const char* back_of_a_view_parameter(std::string_view text)
    {
        const char* last = &text.back();

        return last;
    }

    std::int32_t* data_of_a_span_parameter(std::span<std::int32_t> numbers)
    {
        std::int32_t* begin = numbers.data();

        return begin;
    }

    char data_of_a_local_view_read_after_its_block(std::string_view in)
    {
        const char* pointer = nullptr;

        {
            std::string_view local = in;

            pointer = local.data(); //@ R302
        }

        return *pointer;
    }

    void data_of_a_span_written_after_its_block()
    {
        std::int32_t* pointer = nullptr;

        {
            std::span<std::int32_t> numbers{ g_array };

            pointer = numbers.data(); //@ R302
        }

        *pointer = 5;
    }

    const char* data_of_a_view_parameter(std::string_view in)
    {
        const char* pointer = in.data();

        return pointer;
    }

    std::int32_t* data_of_a_span_parameter_through_a_local(std::span<std::int32_t> in)
    {
        std::int32_t* pointer = in.data();

        return pointer;
    }

    const char* data_of_a_view_of_a_literal()
    {
        std::string_view text    = "constant";
        const char*      pointer = text.data();

        return pointer;
    }

    char front_of_a_view_of_the_callers_string(const std::string& text)
    {
        std::string_view view  = text;
        const char&      first = view.front();

        return first;
    }

    const char& front_of_a_view_returned_by_reference(const std::string& text)
    {
        std::string_view view  = text;
        const char&      first = view.front();

        return first;
    }
} // namespace corpus
