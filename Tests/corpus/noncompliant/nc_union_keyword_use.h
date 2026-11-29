/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_union_keyword_use.h
* Description: Companion header of nc_union_keyword_use.c.
********************************************************************************
*/

/* A vendor header, made a system header the way a compiler's search path would make it.
   The union it defines is the library's, and so is the macro that names it. */
#ifndef NC_UNION_KEYWORD_USE_H
#define NC_UNION_KEYWORD_USE_H

#pragma clang system_header

union vendor_value
{
    int   integer;
    float real;
};

typedef union vendor_value vendor_value_t;

#define VENDOR_VALUE_OF(p) ((union vendor_value*)(p))

#endif
