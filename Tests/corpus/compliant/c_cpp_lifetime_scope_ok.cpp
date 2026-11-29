/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_scope_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) compliant: a pointer or a view given a loan of an object inside a block,
// where nothing reaches that object once the block has ended. The pointer is given another
// value before the block ends; the object is static; the use is inside the block; only
// the pointer's value is used afterwards, passed on or compared. And the shapes where
// code the rule cannot see may give the pointer another value -- its address handed to a
// function, a reference to it bound by a parameter, an alias, a lambda, a constructor or
// an aggregate holding a reference to it, a view's own swap -- or where the loan is taken
// only on a path the use's path excludes: in each the pointer reaches a live object, and
// the lifetime analysis calls each of them definite. A use only dead code holds reaches
// nothing at all.
#include <cstdint>
#include <string>
#include <string_view>

namespace corpus
{
    std::int32_t g_value = 0;          //@ R340
    std::string_view g_view = "kept";  //@ R340

    struct Repointer
    {
        explicit Repointer(std::int32_t*& target) : target(target)
        {
        }

        void repoint()
        {
            target = &g_value;
        }

        std::int32_t*& target;
    };

    struct Slot
    {
        std::int32_t*& target;
    };

    void sink(std::int32_t value);

    void sink_char(char value);

    void sink_pointer(const std::int32_t* pointer);

    void reset(std::int32_t** pointer);

    void reset_reference(std::int32_t*& pointer);

    void repointed_before_the_block_ends()
    {
        std::int32_t* pointer = nullptr;

        {
            std::int32_t local = 1;

            pointer = &local; //@ R302 R343
            sink(*pointer);
            pointer = &g_value;
        }

        *pointer = 2;
    }

    void static_object()
    {
        const std::int32_t* pointer = nullptr;

        {
            static const std::int32_t kept = 1;

            pointer = &kept; //@ R302
        }

        sink(*pointer);
    }

    void used_inside_the_block()
    {
        {
            std::int32_t  local   = 1;
            std::int32_t* pointer = &local;

            *pointer = 2;
        }
    }

    void only_the_value_afterwards()
    {
        std::int32_t* pointer = nullptr;

        {
            std::int32_t local = 1;

            pointer = &local; //@ R302 R343
        }

        sink_pointer(pointer);

        if (pointer != nullptr)
        {
            sink(0);
        }
    }

    void address_handed_to_a_function()
    {
        std::int32_t* pointer = nullptr;

        {
            std::int32_t local = 1;

            pointer = &local; //@ R343
            reset(&pointer);
        }

        *pointer = 2;
    }

    void bound_by_a_parameter()
    {
        std::int32_t* pointer = nullptr;

        {
            std::int32_t local = 1;

            pointer = &local; //@ R343
            reset_reference(pointer);
        }

        *pointer = 2;
    }

    void repointed_through_an_alias()
    {
        std::int32_t*  pointer = nullptr;
        std::int32_t*& alias   = pointer;

        {
            std::int32_t local = 1;

            pointer = &local; //@ R343
            alias   = &g_value;
        }

        *pointer = 2;
    }

    void repointed_through_a_lambda()
    {
        std::int32_t* pointer = nullptr;
        auto          repoint = [&pointer]() { pointer = &g_value; };

        {
            std::int32_t local = 1;

            pointer = &local; //@ R343
            repoint();
        }

        *pointer = 2;
    }

    void repointed_through_a_constructor()
    {
        std::int32_t* pointer = nullptr;

        {
            std::int32_t local = 1;
            Repointer    keeper(pointer);

            pointer = &local; //@ R343
            keeper.repoint();
        }

        *pointer = 2;
    }

    void repointed_through_an_aggregate()
    {
        std::int32_t* pointer = nullptr;

        {
            std::int32_t local = 1;
            Slot         slot{ pointer };

            pointer     = &local; //@ R343
            slot.target = &g_value;
        }

        *pointer = 2;
    }

    void view_swapped_away()
    {
        std::string_view view;

        {
            std::string text = "abc";

            view = text;
            view.swap(g_view);
        }

        sink_char(view.front());
    }

    void used_only_where_nothing_runs()
    {
        std::int32_t* pointer = &g_value;

        {
            std::int32_t local = 1;

            pointer = &local; //@ R302 R343
        }

        if (false) //@ R301
        {
            *pointer = 2; //@ R300
        }
    }

    void loan_on_a_path_the_use_excludes(bool chosen)
    {
        std::int32_t* pointer = &g_value;

        {
            std::int32_t local = 1;

            if (chosen)
            {
                pointer = &local; //@ R343
            }

            if (chosen)
            {
                pointer = &g_value;
            }
        }

        *pointer = 2;
    }
} // namespace corpus
