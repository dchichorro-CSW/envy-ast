/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: project.h
* Description: Header of the whole-program case nc_defining_name_system_macro_params.
********************************************************************************
*/

/* The project's own macro, which names its parameters itself. */
#ifndef PROJECT_H
#define PROJECT_H

#include <stdint.h>

#define PROJECT_CALLBACK(name) typedef int32_t (*name)(int32_t count, void* data)

#endif
