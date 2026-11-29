/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ref_ctor_const_members.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1 in a constructor's initializer list: the
 * parameter, or a pointer the object holds, is bound only to members that are a pointer or
 * reference to const, through which nothing can be written, so the parameter's target could
 * be const. Each constructor taking a reference stands beside its twin taking a pointer,
 * and both are reported.
 */
#include <cstdint>

namespace corpus
{
struct Holder
{
    std::uint8_t* data;
};

class WatchRef
{
public:
    explicit WatchRef(Holder& holder) : watched_(&holder)       //@ R392
    {
    }

    std::uint8_t first() const
    {
        return *watched_->data;
    }

private:
    const Holder* watched_;
};

class WatchPtr
{
public:
    explicit WatchPtr(Holder* holder) : watched_(holder)        //@ R392
    {
    }

    std::uint8_t first() const
    {
        return *watched_->data;
    }

private:
    const Holder* watched_;
};

class PeekRef
{
public:
    explicit PeekRef(Holder& holder) : data_(holder.data)       //@ R392
    {
    }

    std::uint8_t first() const
    {
        return *data_;
    }

private:
    const std::uint8_t* data_;
};

class PeekPtr
{
public:
    explicit PeekPtr(Holder* holder) : data_(holder->data)      //@ R392
    {
    }

    std::uint8_t first() const
    {
        return *data_;
    }

private:
    const std::uint8_t* data_;
};

class KeepRef
{
public:
    explicit KeepRef(Holder& holder) : kept_(holder)            //@ R392
    {
    }

    std::uint8_t first() const
    {
        return *kept_.data;
    }

private:
    const Holder& kept_;
};

class KeepPtr
{
public:
    explicit KeepPtr(Holder* holder) : kept_(*holder)           //@ R392
    {
    }

    std::uint8_t first() const
    {
        return *kept_.data;
    }

private:
    const Holder& kept_;
};
} // namespace corpus
