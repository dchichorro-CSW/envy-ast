/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_escaping_member.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.3 (R343).
********************************************************************************
*/

/*
 * R343 non-compliant — MISRA C++:2023 Rule 6.8.3 into a member of '*this'. The
 * object a member function is called on exists before the call and after it, so it
 * outlives everything the call declares: the address of a local, of a by-value
 * parameter or of a local array stored in one of its members dangles as soon as the
 * call returns -- written 'm', 'this->m' or '(*this).m', from a constructor, from a
 * lambda that captured 'this', and into a static data member however it is named.
 *
 * Every one of these was passed over until 2026-10-17, when only a variable named
 * outright was asked about as the destination.
 */
#include <cstdint>

namespace corpus
{
class Cursor
{
public:
    Cursor();
    void         remember_local();
    void         remember_through_this();
    void         remember_through_star_this();
    void         remember_array();
    void         remember_parameter(std::int32_t given);
    void         remember_in_static();
    void         remember_from_lambda();
    std::int32_t peek() const;

private:
    std::int32_t*        position = nullptr;
    static std::int32_t* shared;                //@ R340
};

std::int32_t* Cursor::shared = nullptr;         //@ R340

Cursor::Cursor()
{
    std::int32_t start = 0;
    position = &start;                          //@ R343
}

void Cursor::remember_local()
{
    std::int32_t local = 1;
    position = &local;                          //@ R343
}

void Cursor::remember_through_this()
{
    std::int32_t local = 2;
    this->position = &local;                    //@ R343
}

void Cursor::remember_through_star_this()
{
    std::int32_t local = 3;
    (*this).position = &local;                  //@ R343
}

void Cursor::remember_array()
{
    std::int32_t buffer[2] = { 4, 5 };          //@ R399
    position = buffer;                          //@ R343
}

void Cursor::remember_parameter(std::int32_t given)
{
    position = &given;                          //@ R343
}

void Cursor::remember_in_static()
{
    std::int32_t local = 6;
    shared = &local;                            //@ R343
}

void Cursor::remember_from_lambda()
{
    const auto store = [this]()
    {
        std::int32_t local = 7;
        position = &local;                      //@ R343
    };

    store();
}

std::int32_t Cursor::peek() const
{
    return *position;
}
} // namespace corpus
