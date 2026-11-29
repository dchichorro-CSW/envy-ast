/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_param_declarations.h
* Description: Companion header of c_pp_param_declarations.c.
********************************************************************************
*/

/* Companion header for c_pp_param_declarations.c, and the subject of it: macros that
   generate declarations, whose parameters are types and the names declared -- never
   an expression for an operator to bind into. Each shape is told by a keyword no
   expression can hold. The paste in PD_HANDLE is Rule 20.10's, not this rule's, and
   the two attributes are Dir 1.2's. The two external declarations are made here,
   where Rule 8.19 wants them. */
#ifndef C_PP_PARAM_DECLARATIONS_H
#define C_PP_PARAM_DECLARATIONS_H

#include <stdint.h>

/* A type followed by a qualifier. */
#define PD_CONST_CAST(T, p)        ((T const *)(p))
#define PD_VOLATILE_CAST(T, p)     ((T volatile *)(p))
#define PD_CONST_PTR(T, name)      T const *name

/* A name declared after a pointer to a type a keyword opens. */
#define PD_STATIC_PTR(T, name)     static T *name
#define PD_HANDLE(name)            typedef struct name##_s *name  //@ R144
#define PD_EXTERN_PTR_PTR(T, name) extern T **name
#define PD_CONST_TEXT(name)        const char *const name

/* A name declared in the parenthesis of a declarator. */
#define PD_FN_TYPE(ret, name)      typedef ret (*name)(void)
#define PD_ROWS_TYPE(T, name)      typedef T (*name)[4]
#define PD_STATIC_FN(ret, name)    static ret (*name)(int32_t value)

/* A name or a type after an attribute or an alignment specifier. */
#define PD_WEAK(fn)                __attribute__((weak)) fn  //@ R202
#define PD_PACKED(tag)             struct __attribute__((packed)) tag  //@ R202
#define PD_ALIGNED(T, name)        _Alignas(8) T name

/* A bit-field's name, before its width -- which is an expression, and delimited. */
#define PD_FIELD(T, name)          T name : 3U;
#define PD_FLAG(name)              uint32_t name : 1U;
#define PD_WIDTH(T, name, n)       T name : (n);

/* A name beside one that becomes a macro only later, and not an operator. */
#define PD_LATE_DECLARE(dec)       PD_LATE_STORAGE dec
#define PD_LATE_STORAGE            static

PD_EXTERN_PTR_PTR(int32_t, pd_table);
PD_WEAK(int32_t pd_optional(void));

#endif
