/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lifetime_dangling_temporary.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) non-compliant: a local reference, pointer, view or iterator left
// referring to a temporary that its own initialization -- or the assignment that gave it
// its value -- destroys, and then reached through. The compiler warns of each of these,
// and the temporary is the binding's only source: what the variable refers to is gone
// before the next statement runs. Each access is reported; an assignment that gives the
// variable another value ends the claim. Last, a template whose string specialization
// reads through a pointer into its temporary: reported at the pattern's place, though the
// view's specialization, which reads through the same line, reaches a live literal.
#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace corpus
{
    std::string make_text();

    std::vector<std::int32_t> make_numbers();

    const std::string& keep(const std::string& text [[clang::lifetimebound]]);

    void sink(std::int32_t value);

    void sink_char(char value);

    void pointer_into_a_temporary_string()
    {
        const char* text = std::string("abc").c_str();
        sink_char(*text); //@ R341
    }

    void view_of_a_temporary_string()
    {
        std::string_view text = make_text();
        sink_char(text.front()); //@ R341
    }

    void iterator_into_a_temporary_vector()
    {
        auto first = make_numbers().begin();
        sink(*first); //@ R341
    }

    void pointer_into_a_temporary_vector()
    {
        const std::int32_t* data = make_numbers().data();
        sink(data[0U]); //@ R341
    }

    void reference_into_a_temporary_vector()
    {
        const std::int32_t& element = make_numbers().front();
        sink(element); //@ R341
    }

    void reference_to_the_larger_of_two_temporaries()
    {
        const std::int32_t& larger = std::max(1, 2);
        sink(larger); //@ R341
    }

    void reference_through_an_annotated_function()
    {
        const std::string& text = keep(make_text());
        sink_char(text.front()); //@ R341
    }

    void view_assigned_a_temporary()
    {
        std::string_view text;

        text = std::string("abc");
        sink_char(text.front()); //@ R341
    }

    void pointer_assigned_into_a_temporary()
    {
        const char* text = "first";

        sink_char(*text);
        text = make_text().c_str();
        sink_char(*text); //@ R341

        text = "kept";
        sink_char(*text);
    }

    template <typename Text> char first_of_a_temporary(const char* source)
    {
        const char* pointer = Text(source).data();

        return *pointer; //@ R341
    }

    void both_specializations()
    {
        sink_char(first_of_a_temporary<std::string>("x"));
        sink_char(first_of_a_temporary<std::string_view>("y"));
    }
} // namespace corpus
