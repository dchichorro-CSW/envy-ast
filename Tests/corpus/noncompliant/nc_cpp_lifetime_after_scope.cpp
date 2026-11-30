/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lifetime_after_scope.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) non-compliant: a pointer, a view or an iterator that takes a loan of an
// object inside a block, unconditionally and from that object alone, and is used after the
// block has ended and destroyed the object -- answered from Clang's lifetime analysis
// where it is definite. The standard's own example for Rule 6.8.3 comes first: two
// pointers of one block copy the address between them, which that rule allows, and the
// outer one is written through after the block. Where Rule 6.8.3 reports the assignment
// that stores the address too, both are reported: each asks its own question. Then the
// block left through a goto to a label before the use, which ends the object at the goto;
// a goto elsewhere in the function, before the loan or after the use; a goto back to a
// label between the end and the use, the use reached first on the way down; and a switch
// that lies wholly between the end and the use. Rules 0.1.1 and 11.6.1 report the values
// these pointers are first given and never use, and the objects defined without one.
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace corpus
{
    struct Node
    {
        std::int32_t value;
        Node*        next;
    };

    std::int32_t g_value = 0; //@ R340

    void sink(std::int32_t value);

    void sink_char(char value);

    void copied_between_pointers_of_one_block()
    {
        std::int8_t* outer; //@ R401

        {
            std::int8_t* inner = nullptr;
            std::int8_t  local; //@ R401

            inner = &local; //@ R302
            outer = inner;
        }

        *outer = 0; //@ R341
    }

    void stored_in_an_outer_pointer()
    {
        std::int32_t* pointer = nullptr;

        {
            std::int32_t local = 1;

            pointer = &local; //@ R302 R343
        }

        *pointer = 2; //@ R341
    }

    void view_of_a_string_of_the_block()
    {
        std::string_view view;

        {
            std::string text = "abc";

            view = text;
        }

        sink_char(view.front()); //@ R341
    }

    void member_called_through_a_pointer()
    {
        std::vector<std::int32_t>* numbers = nullptr;

        {
            std::vector<std::int32_t> local{ 1 };

            numbers = &local; //@ R302 R343
        }

        numbers->push_back(2); //@ R341
    }

    void member_read_through_a_pointer()
    {
        Node* head = nullptr;

        {
            Node node{ 1, nullptr };

            head = &node; //@ R302 R343
        }

        sink(head->value); //@ R341
    }

    void through_a_copy()
    {
        std::int32_t* pointer = nullptr;

        {
            std::int32_t  local = 1;
            std::int32_t* copy  = &local;

            pointer = copy; //@ R302
        }

        *pointer = 1; //@ R341
    }

    void through_a_reference()
    {
        std::int32_t* pointer; //@ R401

        {
            std::int32_t  local     = 0;
            std::int32_t& reference = local;

            pointer = &reference;
        }

        *pointer = 3; //@ R341
    }

    std::int32_t read_in_a_return()
    {
        const std::int32_t* pointer = nullptr;

        {
            const std::int32_t local = 4;

            pointer = &local; //@ R302 R343
        }

        return *pointer; //@ R341
    }

    void into_a_vector_of_the_block()
    {
        const std::int32_t* pointer = nullptr;

        {
            std::vector<std::int32_t> local{ 1, 2 };

            pointer = &local.front(); //@ R302
        }

        sink(*pointer); //@ R341
    }

    void iterator_of_a_vector_of_the_block()
    {
        std::vector<std::int32_t>::iterator position;

        {
            std::vector<std::int32_t> local{ 1, 2 };

            position = local.begin();
        }

        sink(*position); //@ R341
    }

    void block_left_through_a_goto()
    {
        std::int32_t* pointer = &g_value;

        {
            std::int32_t local = 1;

            pointer = &local; //@ R302 R343
            goto done;        //@ R386
        }

    done:
        *pointer = 2; //@ R341
    }

    void goto_before_the_loan(bool skipped)
    {
        if (skipped)
        {
            goto start; //@ R386
        }

        sink(3);

    start:
        std::int32_t* pointer = &g_value;

        {
            std::int32_t local = 1;

            pointer = &local; //@ R302 R343
        }

        *pointer = 2; //@ R341
    }

    void goto_after_the_use(bool skipped)
    {
        std::int32_t* pointer = &g_value;

        {
            std::int32_t local = 1;

            pointer = &local; //@ R302 R343
        }

        *pointer = 2; //@ R341

        if (skipped)
        {
            goto out; //@ R386
        }

        sink(1);

    out:
        sink(2);
    }

    void goto_back_before_the_use(std::int32_t count)
    {
        std::int32_t* pointer = &g_value;

        {
            std::int32_t local = 1;

            pointer = &local; //@ R302 R343
        }

    again:
        sink(count);

        if (count > 0)
        {
            --count;
            goto again; //@ R386 R388
        }

        *pointer = 2; //@ R341
    }

    void switch_between_the_end_and_the_use(std::int32_t step)
    {
        std::int32_t* pointer = &g_value;

        {
            std::int32_t local = 1;

            pointer = &local; //@ R302 R343
        }

        switch (step)
        {
        case 1:
        {
            sink(1);
            break;
        }
        default:
        {
            break;
        }
        }

        *pointer = 2; //@ R341
    }
} // namespace corpus
