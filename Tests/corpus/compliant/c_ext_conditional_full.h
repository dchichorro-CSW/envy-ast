/* A vendor's header, made a system header as a search path would make it. Its macro
   omits the middle operand, which is the implementation's own affair. */
#ifndef C_EXT_CONDITIONAL_FULL_H
#define C_EXT_CONDITIONAL_FULL_H

#pragma GCC system_header

#define VENDOR_OR_ZERO( x ) ( ( x ) ?: 0 )

#endif
