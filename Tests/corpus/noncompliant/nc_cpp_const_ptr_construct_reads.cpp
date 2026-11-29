/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ptr_construct_reads.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1 with the object handed to a
 * constructor: copied, or bound to a parameter that is a reference to const, it is only
 * read, so the parameter's target could be const. Until 2026-10-18 the pointer walk gave
 * up at any constructor and reported none of the pointer halves, while the reference
 * halves were reported. Each function taking a reference stands beside its twin taking a
 * pointer, and both are reported.
 */
#include <cstdint>
#include <string>

namespace corpus
{
struct Record
{
    std::string   name;
    std::uint32_t size;
};

class NameRef
{
public:
    explicit NameRef(Record& record) : name_(record.name)        //@ R392
    {
    }

    std::size_t length() const
    {
        return name_.size();
    }

private:
    std::string name_;
};

class NamePtr
{
public:
    explicit NamePtr(Record* record) : name_(record->name)       //@ R392
    {
    }

    std::size_t length() const
    {
        return name_.size();
    }

private:
    std::string name_;
};

class CopyRef
{
public:
    explicit CopyRef(Record& record) : copy_{ record }           //@ R392
    {
    }

    std::uint32_t size() const
    {
        return copy_.size;
    }

private:
    Record copy_;
};

class CopyPtr
{
public:
    explicit CopyPtr(Record* record) : copy_{ *record }          //@ R392
    {
    }

    std::uint32_t size() const
    {
        return copy_.size;
    }

private:
    Record copy_;
};

std::size_t name_length_ref(Record& record)                     //@ R392
{
    const std::string name(record.name);

    return name.size();
}

std::size_t name_length_ptr(Record* record)                     //@ R392
{
    const std::string name(record->name);

    return name.size();
}

std::uint32_t copied_size_ref(Record& record)                   //@ R392
{
    const Record copy = record;

    return copy.size;
}

std::uint32_t copied_size_ptr(Record* record)                   //@ R392
{
    const Record copy = *record;

    return copy.size;
}
} // namespace corpus
