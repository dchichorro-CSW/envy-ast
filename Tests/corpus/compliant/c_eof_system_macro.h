/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_eof_system_macro.h
* Description: Header included by c_eof_cast_back.c.
********************************************************************************
*/

/* A vendor's stream header, made a system header the way a compiler's search path would
   make it. Its read macro builds the character it returns through unsigned char and back to
   int, as a getc written as a macro may -- the library's own conversions, not the
   program's. */
#ifndef C_EOF_SYSTEM_MACRO_H
#define C_EOF_SYSTEM_MACRO_H

#pragma clang system_header

int vendor_next_byte(void);

#define VENDOR_GETC() ((int)(unsigned char)vendor_next_byte())

#endif
