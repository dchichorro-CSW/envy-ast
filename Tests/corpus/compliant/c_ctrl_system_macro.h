/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ctrl_system_macro.h
* Description: Companion header of c_ctrl_system_macro.c.
********************************************************************************
*/

/* A library header, made a system header the way a compiler's search path would make it.
   Its macros write whole control statements and the declarations inside them, in the
   shapes the Windows SDK's FD_SET and BSD's <sys/queue.h> use. */
#ifndef C_CTRL_SYSTEM_MACRO_H
#define C_CTRL_SYSTEM_MACRO_H

#pragma clang system_header

struct sys_node
{
    struct sys_node *next;
};

#define SYS_FIRST(h) ((h)->next)
#define SYS_NEXT(e)  ((e)->next)

#define SYS_CLEAR(x) \
    do \
    { \
        (x) = 0; \
    } while (0, 0)

#define SYS_STORE(p, v) \
    do \
    { \
        switch (sizeof(*(p))) \
        { \
        case 4: \
            *(p) = (v); \
            break; \
        default: \
            break; \
        } \
    } while (0)

#define SYS_FOREACH_SAFE(var, head, tvar) \
    for ((var) = SYS_FIRST((head)); ((var) != 0) && (((tvar) = SYS_NEXT((var))), 1); \
         (var) = (tvar))

#define SYS_SCAN(var, head) for ((var) = SYS_FIRST((head));; (var) = SYS_NEXT(var))

#define SYS_RAMP(x) \
    for ((x) = 0.0f; (x) < 1.0f; (x) += 0.25f) \
    { \
    }

#define SYS_SWAP(a, b) \
    do \
    { \
        int32_t _Tmp = (a); \
        (a)          = (b); \
        (b)          = _Tmp; \
    } while (0)

#define SYS_COUNT(n, out) \
    do \
    { \
        uint32_t __i; \
        for (__i = 0U; __i < (n); __i++) \
        { \
            (out)++; \
        } \
    } while (0)

#endif
