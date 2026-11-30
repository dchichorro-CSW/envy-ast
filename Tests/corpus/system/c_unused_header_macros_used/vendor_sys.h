/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: vendor_sys.h
* Description: Header of the whole-program case c_unused_header_macros_used.
********************************************************************************
*/

/* A vendor's header, made a system header the way a compiler's search path would make
   it -- everything after the pragma is the implementation's. */
#ifndef C_UNUSED_HEADER_MACROS_VENDOR_SYS_H
#define C_UNUSED_HEADER_MACROS_VENDOR_SYS_H

#pragma GCC system_header

#define VENDOR_SYS_NEVER_USED 5U
#define VENDOR_SYS_NEVER_CALLED(x) ((x) + 1U)

#endif
