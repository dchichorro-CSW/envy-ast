/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: handler.h
* Description: Header of the whole-program case nc_macro_static_function_twice.
********************************************************************************
*/

/* A macro that writes a function's prototype and its definition, both at the one place
   it is expanded -- with internal linkage, so each unit that expands it defines a
   function of its own under one name, which Rule 5.9 asks not to do. The fact kept for
   each place was the prototype, which defines nothing, and the rule never saw either
   definition. */
#ifndef HANDLER_H
#define HANDLER_H

#include <stdint.h>

#define HANDLER( fn )                                                                  \
    static int32_t fn( int32_t v );                                                    \
    static int32_t fn( int32_t v )                                                     \
    {                                                                                  \
        return v + 1;                                                                  \
    }

#endif
