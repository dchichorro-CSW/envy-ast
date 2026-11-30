/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_extended_temporary.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) compliant: temporaries that live as long as what refers to them, and
// views whose only use reads the view itself. A reference bound directly to a temporary
// extends its life to the reference's own; a range-for statement keeps the range it
// iterates; an initializer list keeps its array for the declaration that names it; a view
// asked only its size reaches nothing of what it views; a pointer made by new refers to
// an object the new-expression created, not to the temporary inside it, and an aggregate
// whose member was left on a temporary is not itself a reference, a pointer or a view --
// reading another member of it reaches a live object. A container of views filled with
// temporaries is the compiler's warning, but no element is reached.
#include <cstdint>
#include <initializer_list>
#include <string>
#include <string_view>
#include <vector>

namespace corpus
{
    std::string make_text();

    std::vector<std::int32_t> make_numbers();

    struct Holder
    {
        std::string_view view;
    };

    void sink(std::int32_t value);

    void sink_char(char value);

    void reference_extends_the_temporary()
    {
        const std::string& text = make_text();
        sink_char(text.front());
    }

    void range_for_keeps_its_range()
    {
        for (const std::int32_t number : make_numbers())
        {
            sink(number);
        }
    }

    void initializer_list_keeps_its_array()
    {
        const std::initializer_list<std::int32_t> numbers = { 1, 2, 3 };

        for (const std::int32_t number : numbers)
        {
            sink(number);
        }
    }

    void view_asked_its_size()
    {
        const std::string_view text = make_text();
        sink(static_cast<std::int32_t>(text.size()));
    }

    void views_into_a_container_reached_nowhere()
    {
        std::vector<std::string_view> views;

        views.push_back(make_text());
        sink(static_cast<std::int32_t>(views.size()));
    }

    struct Pair
    {
        std::string_view view;
        std::int32_t     count;
    };

    std::int32_t aggregate_member_left_on_a_temporary()
    {
        Pair pair{ std::string("abc"), 3 };

        return pair.count;
    }

    void view_made_by_new()
    {
        std::string_view* view = new std::string_view(std::string("abc")); //@ R456
        sink(static_cast<std::int32_t>(view->size()));
        delete view; //@ R456
    }

    void pointer_made_by_new()
    {
        Holder* held = new Holder{ make_text() }; //@ R456
        sink(static_cast<std::int32_t>(held->view.size()));
        delete held; //@ R456
    }
} // namespace corpus
