/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnecessary_write_system_macro.h
* Description: Header included by c_cpp_unnecessary_write_exclusions.cpp.
********************************************************************************
*/

/* A vendor header, made a system header the way a compiler's search path would make it:
   macros that store into the object they are given, shaped as the library chose. The
   pragma that makes it one is itself a C++ finding, on the line before it takes effect. */
#ifndef C_CPP_UNNECESSARY_WRITE_SYSTEM_MACRO_H
#define C_CPP_UNNECESSARY_WRITE_SYSTEM_MACRO_H

#pragma clang system_header //@ R450

#define VENDOR_RESET(object) ((object) = 0)
#define VENDOR_STORE(object, value) ((object) = (value))

#endif
