/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_union_keyword_use.h
* Description: Companion header of c_union_keyword_use.c.
********************************************************************************
*/

/* A vendor header, made a system header the way a compiler's search path would make it.
   The union, its typedef and the macro naming it are the library's. */
#ifndef C_UNION_KEYWORD_USE_H
#define C_UNION_KEYWORD_USE_H

#pragma clang system_header

union vendor_word
{
    int   integer;
    float real;
};

typedef union vendor_word vendor_word_t;

#define VENDOR_WORD_SIZE ((int)sizeof(union vendor_word))

#endif
