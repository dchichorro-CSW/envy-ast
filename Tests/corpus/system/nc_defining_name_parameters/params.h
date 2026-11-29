/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: params.h
* Description: Header of the whole-program case nc_defining_name_parameters.
********************************************************************************
*/

/* The interface of params.c. The parameter of this prototype reuses an external name
   as the definition's does, and both are reported. */
#ifndef NC_DEFINING_NAME_PARAMETERS_PARAMS_H
#define NC_DEFINING_NAME_PARAMETERS_PARAMS_H

#include <stdint.h>

extern int32_t second(int32_t g_two);            //@ R070
extern int32_t params_total(void);

#endif
