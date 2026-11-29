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
