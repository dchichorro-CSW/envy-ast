/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_init_system_macro.h
* Description: Companion header of c_init_system_macro.c.
********************************************************************************
*/

/* A vendor header, made a system header the way a compiler's search path would make it.
   Its initializer macros are shaped as the library chose, which is not the project's to
   change: a lock whose spin array is partly filled, a table naming one member twice, a
   pair written without its inner braces. */
#ifndef C_INIT_SYSTEM_MACRO_H
#define C_INIT_SYSTEM_MACRO_H

#pragma clang system_header

struct vlock
{
    unsigned int state;
    int          spins[4];
};

struct vtab
{
    int n;
};

struct vpair
{
    struct
    {
        int a;
        int b;
    } in;
    int c;
};

#define VLOCK_INIT { 0U, { 0, 0 } }
#define VTABLE_INIT { .n = 1, .n = 2 }
#define VPAIR_INIT { 1, 2, 3 }
#define VTABLE_LITERAL ((struct vtab){ .n = 3, .n = 4 })

#endif
