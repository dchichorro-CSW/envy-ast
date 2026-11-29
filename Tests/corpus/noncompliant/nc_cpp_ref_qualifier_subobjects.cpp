/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_ref_qualifier_subobjects.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.4 (R344).
********************************************************************************
*/

/*
 * R344 non-compliant — MISRA C++:2023 Rule 6.8.4, a member handing back part of its
 * own object without a ref-qualifier.
 *
 * Every return expression below designates '*this' or a subobject of it, so each
 * member can be called on a temporary and give its caller a reference or pointer
 * into an object destroyed at the end of the full expression. The subobjects are of
 * every kind the walk has to reach: a data member, its address, an element of an
 * array member and its address, the array member decayed to a pointer, an element
 * written index first, a member of a member, a member of a base, the base itself, a
 * member of an anonymous union, and 'this' converted to a pointer to void. Then a
 * class template whose member's type is its parameter, instantiated with an object
 * type, and a second one instantiated with a reference type as well: one
 * instantiation holding an object is enough for the finding at its accessor. And a
 * compound assignment written to return '*this', beside a defaulted copy assignment
 * whose 'return *this' nobody wrote and which is not asked. Fixed on 2026-10-18 to
 * stop at what a pointer or reference member leads to and to pass over a defaulted
 * operator, the walk must still go through all of these.
 */
#include <cstdint>

namespace corpus
{
struct Cell
{
    std::int32_t value;
    std::int32_t marks[2];
};

class Base
{
public:
    std::int32_t base_value = 0;
};

class Grid : public Base
{
public:
    std::int32_t& value()                           //@ R344
    {
        return held;
    }

    std::int32_t* address()                         //@ R344
    {
        return &held;
    }

    std::int32_t& cell(std::int32_t index)          //@ R344
    {
        return cells[index];
    }

    std::int32_t* cell_address(std::int32_t index)  //@ R344
    {
        return &cells[index];
    }

    std::int32_t* first_cell()                      //@ R344
    {
        return cells;
    }

    std::int32_t& index_first(std::int32_t index)   //@ R344
    {
        return index[cells];
    }

    std::int32_t& nested()                          //@ R344
    {
        return this->inner.marks[1];
    }

    std::int32_t& nested_through_star()             //@ R344
    {
        return (*this).inner.value;
    }

    std::int32_t& of_base()                         //@ R344
    {
        return base_value;
    }

    Base& as_base()                                 //@ R344
    {
        return *this;
    }

    std::int32_t& of_union()                        //@ R344
    {
        return whole;
    }

    void* as_void()                                 //@ R344
    {
        return this;
    }

private:
    std::int32_t held     = 0;
    std::int32_t cells[4] = {0, 0, 0, 0};
    Cell         inner{0, {0, 0}};
    union                                           //@ R407
    {
        std::int32_t whole = 0;
        std::int16_t halves[2];
    };
};

template <typename T>
class Slot
{
public:
    explicit Slot(T initial) : held(initial)
    {
    }

    T& get()                                        //@ R344
    {
        return held;
    }

private:
    T held;
};

template <typename T>
class Shared
{
public:
    explicit Shared(T initial) : held(initial)
    {
    }

    T& get()                                        //@ R344
    {
        return held;
    }

private:
    T held;
};

struct Tally
{
    std::int32_t sum;

    Tally& operator=(const Tally& other) = default;

    Tally& operator+=(std::int32_t value)           //@ R344
    {
        sum += value;

        return *this;
    }
};

std::int32_t read_slots(std::int32_t& outside, Tally& tally, const Tally& start)
{
    Slot<std::int32_t>    own(1);
    Shared<std::int32_t>  kept(2);
    Shared<std::int32_t&> borrowed(outside);

    tally = start;
    tally += own.get() + kept.get() + borrowed.get();

    return tally.sum;
}
} // namespace corpus
