#include "handle.h"

union handle                                  //@ R133
{
    int32_t integer;
    float   real;
};

int32_t handle_read(const union handle* value)
{
    return value->integer;
}
