/* A macro that writes a function's prototype and its definition, with internal linkage,
   expanded in one unit only. The prototype and the definition are two facts now, and
   they are one function: Rule 5.9 is not told its name is reused, and Rule 8.3 finds
   the two spelling it alike. */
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
