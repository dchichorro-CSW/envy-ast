/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_union_keyword_use.h
* Description: Companion header of nc_cpp_union_keyword_use.cpp.
********************************************************************************
*/

/* A vendor header, made a system header the way a compiler's search path would make it.
   The union it defines is the library's, and so is the macro that names it. The pragma
   that makes it one is itself a C++ finding, on the line before it takes effect. */
#ifndef NC_CPP_UNION_KEYWORD_USE_H
#define NC_CPP_UNION_KEYWORD_USE_H

#pragma clang system_header //@ R450

union vendor_value
{
    int   integer;
    float real;
};

typedef union vendor_value vendor_value_t;

#define VENDOR_VALUE_OF(p) ((union vendor_value*)(p))

#endif
