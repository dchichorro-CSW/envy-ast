/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_instantiation.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) compliant: one template, instantiated for a string and for a view.
// In the string's specialization the temporary the pointer, the iterator or the reference
// is taken from dies at the end of its declaration, and the compiler warns of it there --
// at the pattern's place, which the view's specialization shares; but only the view's
// specialization reads through it, and a view's data(), begin() and front() point into the
// literal the view refers to, which lives. A warning the compiler gave while instantiating
// one specialization is about that one alone.
#include <cstdint>
#include <string>
#include <string_view>
#include <type_traits>

namespace corpus
{
    void sink_char(char value);

    template <typename Text> char first_through_an_iterator(const char* source)
    {
        auto position = Text(source).begin();

        if constexpr (std::is_same_v<Text, std::string_view>)
        {
            return *position;
        }
        else
        {
            return 'a';
        }
    }

    template <typename Text> char first_through_a_pointer(const char* source)
    {
        const char* pointer = Text(source).data();

        if constexpr (std::is_same_v<Text, std::string_view>)
        {
            return *pointer;
        }
        else
        {
            return 'b';
        }
    }

    template <typename Text> void first_through_a_reference(const char* source)
    {
        const char& first = Text(source).front();

        if constexpr (std::is_same_v<Text, std::string_view>)
        {
            sink_char(first);
        }
    }

    void every_specialization()
    {
        first_through_a_reference<std::string>("x");
        first_through_a_reference<std::string_view>("y");

        sink_char(first_through_an_iterator<std::string>("x"));
        sink_char(first_through_an_iterator<std::string_view>("y"));
        sink_char(first_through_a_pointer<std::string>("x"));
        sink_char(first_through_a_pointer<std::string_view>("y"));
    }
} // namespace corpus
