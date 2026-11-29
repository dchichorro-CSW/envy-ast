/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: counter.h
* Description: Header of the whole-program case nc_macro_declaration_and_definition.
********************************************************************************
*/

/* A macro that writes an object's declaration and its definition, both at the one
   place it is expanded. The whole-program phase kept one fact per place, and which one
   it kept was the order the facts arrived in -- the declaration, on this group, which
   Rules 2.8 and 8.6 pass over, so neither finding below was ever made. */
#ifndef COUNTER_H
#define COUNTER_H

#include <stdint.h>

#define DEFINE_COUNTER( name ) extern int32_t name; int32_t name = 0;

#endif
