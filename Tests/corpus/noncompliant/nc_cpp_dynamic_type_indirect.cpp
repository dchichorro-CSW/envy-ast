/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_dynamic_type_indirect.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 15.1.1 (R417).
********************************************************************************
*/

/*
 * R417 non-compliant — MISRA C++:2023 Rule 15.1.1 reached through a member the
 * constructor or destructor calls on 'this'. The member is part of the object under
 * construction, so what it does on every call it does to that object: here a
 * virtual call or a typeid of '*this', directly or through a second member, from a
 * member of the class itself or of a base, written 'f()' or 'this->f()', and from a
 * default member initializer, which the amplification makes part of the
 * constructor. The finding is at the call the constructor makes, which is where the
 * standard's own example marks bar().
 *
 * All of these were passed over until 2026-10-17, as the indirect half.
 */
#include <cstdint>
#include <typeinfo>

namespace corpus
{
class Shape
{
public:
    Shape();
    virtual ~Shape();
    virtual std::int32_t sides() const;

    void         describe() const;
    void         first_step() const;
    void         second_step() const;
    std::int32_t counted() const;

private:
    std::int32_t edges = counted();             //@ R417
};

void Shape::describe() const
{
    static_cast<void>(typeid(*this));           //@ R367
}

void Shape::first_step() const
{
    second_step();
}

void Shape::second_step() const
{
    static_cast<void>(sides());
}

std::int32_t Shape::counted() const
{
    return sides();
}

Shape::Shape()
{
    describe();                                 //@ R417
    this->first_step();                         //@ R417
}

Shape::~Shape()
{
    first_step();                               //@ R417
}

class Panel
{
public:
    virtual ~Panel();
    virtual void refresh();

    void redraw()
    {
        refresh();
    }
};

class Window : public Panel
{
public:
    Window()                                    //@ R418
    {
        redraw();                               //@ R417
    }
};
} // namespace corpus
