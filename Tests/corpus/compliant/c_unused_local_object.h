/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_unused_local_object.h
* Description: Companion header of c_unused_local_object.c.
********************************************************************************
*/

/* A vendor header, made a system header the way a compiler's search path would make it.
   Its macro declares a scratch object in the block that expands it, which the library
   chose and the project cannot change, and nothing in the project names it. */
#ifndef C_UNUSED_LOCAL_OBJECT_H
#define C_UNUSED_LOCAL_OBJECT_H

#pragma clang system_header

#include <stdint.h>

#define VENDOR_DECLARE_SCRATCH() int32_t vendor_scratch = 0

#endif
