/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_lambda_census.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) compliant: a lambda's body that ends an object one of the enclosing
// function's variables names, and then reaches it through that variable -- where code
// outside the body may give the variable a new value or the union a new member first:
// another lambda that captures it by reference, called between the two, or a pointer to
// it the enclosing function stored. A lambda's body is asked on its own, so a variable of
// the function around it is one that body cannot follow, and nothing is claimed of it.
// Rule 21.6.2 reports each delete and each call to free.
#include <cstdint>
#include <cstdlib>

namespace corpus
{
    struct Gauge
    {
        std::int32_t reading = 0;

        ~Gauge();
    };

    union Number //@ R407
    {
        std::int32_t integer;
        float        real;
    };

    void sink(std::int32_t value);

    void sink_real(float value);

    Gauge* make_gauge();

    Gauge** g_slot = nullptr; //@ R340

    std::int32_t* allocate_number(); // with malloc

    void refresh(); // gives *g_slot a new object

    void renewed_by_another_lambda()
    {
        Gauge* gauge = make_gauge();
        auto   renew = [&gauge]() { gauge = make_gauge(); };
        auto   body  = [&]() //@ R358
        {
            delete gauge; //@ R456
            renew();
            gauge->reading = 1;
        };

        body();
        delete gauge; //@ R456
    }

    void renewed_through_a_stored_pointer()
    {
        Gauge* gauge = make_gauge();
        auto   body  = [&]() //@ R358
        {
            delete gauge; //@ R456
            refresh();
            sink(gauge->reading);
        };

        g_slot = &gauge; //@ R343
        body();
    }

    void member_made_active_by_another_lambda()
    {
        Number number;
        auto   set_real = [&number]() { number.real = 1.0F; };
        auto   body     = [&]() //@ R358
        {
            number.integer = 1;
            set_real();
            sink_real(number.real);
        };

        body();
    }

    void reallocated_by_another_lambda()
    {
        std::int32_t* value = allocate_number();
        auto          renew = [&value]() { value = allocate_number(); };
        auto          body  = [&]() //@ R358
        {
            std::free(value); //@ R456
            renew();
            *value = 2;
        };

        body();
        std::free(value); //@ R456
    }
} // namespace corpus
