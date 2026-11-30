/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: tests.h
* Description: Header of the whole-program case c_unused_header_macros_by_name.
********************************************************************************
*/

/* Read by b.c alone, and testing a name another header defines. */
#ifndef C_UNUSED_HEADER_MACROS_TESTS_H
#define C_UNUSED_HEADER_MACROS_TESTS_H

#include <stdint.h>

#ifndef TESTED_BY_OTHER_HEADER
#define TESTS_VALUE 3U
#else
#define TESTS_VALUE 4U
#endif

#endif
