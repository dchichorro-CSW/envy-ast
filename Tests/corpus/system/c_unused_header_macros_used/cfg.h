/* Read by both units. */
#ifndef C_UNUSED_HEADER_MACROS_CFG_H
#define C_UNUSED_HEADER_MACROS_CFG_H

#include <stdint.h>

#define CFG_EXPANDED_IN_B 1U
#define CFG_TESTED_IFDEF 1
#define CFG_TESTED_DEFINED 1
#define CFG_INNER 2U
#define CFG_OUTER (CFG_INNER + 1U)

#ifndef CFG_DEFAULTED
#define CFG_DEFAULTED 3U
#endif

#endif
