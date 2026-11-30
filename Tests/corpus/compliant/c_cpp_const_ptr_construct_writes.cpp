/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ptr_construct_writes.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1 with the object handed to a constructor
 * that may change it: bound to a reference to non-const, in parentheses or in braces, or
 * its address kept as a pointer to non-const. The qualifier could not be added without
 * changing the constructor too -- the rule's second exception -- so neither half of a
 * pair is reported. The constructor is read as a call is since 2026-10-18; these are the
 * shapes that must stay silent.
 */
#include <cstdint>

namespace corpus
{
struct Counter
{
    std::uint32_t count;
};

class Tally
{
public:
    explicit Tally(Counter& counter) : counter_(counter)
    {
    }

    void bump()
    {
        ++counter_.count;
    }

private:
    Counter& counter_;
};

class Keeper
{
public:
    explicit Keeper(Counter* counter) : counter_(counter)
    {
    }

    void bump()
    {
        ++counter_->count;
    }

private:
    Counter* counter_;
};

void tally_ref(Counter& counter)
{
    Tally tally(counter);

    tally.bump();
}

void tally_ptr(Counter* counter)
{
    Tally tally(*counter);

    tally.bump();
}

void keep_ref(Counter& counter)
{
    Keeper keeper(&counter);

    keeper.bump();
}

void keep_ptr(Counter* counter)
{
    Keeper keeper(counter);

    keeper.bump();
}

void tally_braced_ref(Counter& counter)
{
    Tally tally{ counter };

    tally.bump();
}

void tally_braced_ptr(Counter* counter)
{
    Tally tally{ *counter };

    tally.bump();
}
} // namespace corpus
