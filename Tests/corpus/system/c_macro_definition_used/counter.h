/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: counter.h
* Description: Header of the whole-program case c_macro_definition_used.
********************************************************************************
*/

/* A macro that writes an object's declaration and its definition at the one place it
   is expanded. Since both are kept, the declaration beside the definition must still
   read as the definition's own: the object is used by two units, so Rules 2.8, 8.7 and
   8.9 have nothing to say, and Rule 8.5 counts shared.h alone, the macro's declaration
   lying in the file that defines the object. Until the two were kept apart, the
   declaration was the fact kept, a.c was no defining file, and Rule 8.5 called the
   object declared in two files. */
#ifndef COUNTER_H
#define COUNTER_H

#include <stdint.h>

#define DEFINE_COUNTER( name ) extern int32_t name; int32_t name = 0;

#endif
