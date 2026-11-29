/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user.h
* Description: Header of the whole-program case c_defining_name_parameters.
********************************************************************************
*/

/* The interface of user.c, and a second function the program only declares, whose
   parameter is not named like defs.c's static object. */
#ifndef C_DEFINING_NAME_PARAMETERS_USER_H
#define C_DEFINING_NAME_PARAMETERS_USER_H

#include <stdint.h>

extern int32_t user_total(void);

extern int32_t declared_only(int32_t value);

#endif
