/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_owner_handed_on.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) compliant: a pointer taken through an object that holds what it points
// to -- get() of a unique_ptr, data() of a vector -- kept past the end of the holder,
// where the holder handed what it holds on first: moved into a container or a global that
// outlives it, swapped with one, released into another owner. What the pointer refers to
// is then held elsewhere and alive, though the holder itself is gone, and the lifetime
// analysis calls every one of these definite. The common way to add an object to a
// registry and return a pointer to it is the first. Last, the empty holder's own value
// returned after it was moved from: a null pointer, which reaches nothing.
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

namespace corpus
{
    struct Widget
    {
        std::int32_t value = 0;

        void show() const;
    };

    std::vector<std::unique_ptr<Widget>>   g_widgets; //@ R340
    std::vector<std::vector<std::int32_t>> g_buffers; //@ R340
    std::unique_ptr<Widget>                g_slot;    //@ R340
    std::vector<std::int32_t>              g_kept;    //@ R340
    std::unique_ptr<std::int32_t>          g_number;  //@ R340

    class Registry
    {
    public:
        Widget* add();

    private:
        std::vector<std::unique_ptr<Widget>> widgets_;
    };

    Widget* Registry::add()
    {
        std::unique_ptr<Widget> owned  = std::make_unique<Widget>();
        Widget*                 widget = owned.get();

        widgets_.push_back(std::move(owned));

        return widget;
    }

    Widget* released_into_another_owner()
    {
        std::unique_ptr<Widget> owned  = std::make_unique<Widget>();
        Widget*                 widget = owned.get();

        g_slot.reset(owned.release());

        return widget;
    }

    std::int32_t* buffer_moved_into_a_container()
    {
        std::vector<std::int32_t> numbers{ 1, 2, 3 };
        std::int32_t*             first = numbers.data();

        g_buffers.push_back(std::move(numbers));

        return first;
    }

    void added_inside_a_block()
    {
        Widget* widget = nullptr;

        {
            std::unique_ptr<Widget> owned = std::make_unique<Widget>();

            widget = owned.get(); //@ R302
            g_widgets.push_back(std::move(owned));
        }

        widget->show();
    }

    std::int32_t emplaced_inside_a_block()
    {
        Widget* widget = nullptr;

        {
            std::unique_ptr<Widget> owned = std::make_unique<Widget>();

            widget = owned.get();                     //@ R302
            g_widgets.emplace_back(std::move(owned)); //@ R303
        }

        return widget->value;
    }

    Widget* swapped_with_a_global()
    {
        std::unique_ptr<Widget> owned  = std::make_unique<Widget>();
        Widget*                 widget = owned.get();

        g_slot.swap(owned);

        return widget;
    }

    Widget* moved_into_a_global()
    {
        std::unique_ptr<Widget> owned  = std::make_unique<Widget>();
        Widget*                 widget = owned.get();

        g_slot = std::move(owned);

        return widget;
    }

    void released_inside_a_block()
    {
        std::int32_t* raw = nullptr;

        {
            std::unique_ptr<std::int32_t> owner = std::make_unique<std::int32_t>(1);

            raw = owner.get(); //@ R302
            g_number.reset(owner.release());
        }

        *raw = 2;
    }

    void vector_moved_inside_a_block()
    {
        std::int32_t* pointer = nullptr;

        {
            std::vector<std::int32_t> numbers{ 1, 2 };

            pointer = numbers.data(); //@ R302
            g_kept  = std::move(numbers);
        }

        *pointer = 3;
    }

    Widget* empty_holder_returned()
    {
        std::unique_ptr<Widget> owned = std::make_unique<Widget>();

        g_slot = std::move(owned);

        return owned.get();
    }
} // namespace corpus
