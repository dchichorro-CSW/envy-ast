/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ctrl_system_macro_condition.h
* Description: Companion header of nc_ctrl_system_macro_condition.c.
********************************************************************************
*/

/* A library header, made a system header the way a compiler's search path would make it.
   Its macros are constants and expressions, which a project's own statements use. */
#ifndef NC_CTRL_SYSTEM_MACRO_CONDITION_H
#define NC_CTRL_SYSTEM_MACRO_CONDITION_H

#pragma clang system_header

struct lib_node
{
    struct lib_node *next;
};

#define LIB_ALWAYS   (1 == 1)
#define LIB_NEVER    (0, 0)
#define LIB_FIRST(h) ((h)->next)
#define LIB_NEXT(e)  ((e)->next)
#define LIB_ZERO(name) int32_t name = 0

#endif
