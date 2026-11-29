/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_param_not_expression.c
* Description: Compliant case for MISRA C:2025 Rule 20.7 (R141).
********************************************************************************
*/

/* R141 compliant: macro parameters whose expansion forms no expression, so no
   delimiter is asked of them. Rule 20.7 is about an argument's operators binding into
   the replacement list, which needs the argument to be an expression in the first place.

   Each shape is told by the tokens around the parameter, which the grammar leaves no
   other reading of: a type followed by '*' and then ')' or ','; a piece of a string to
   be concatenated; an operator passed in as a token, between two operands; the type of
   a declaration, followed by the name it declares; a name declared after a type that
   typeof writes, after _Complex, or at the end of the list. All were reported when the
   rule began to read project headers on 2026-10-16 (Lua's lmem.h, lauxlib.h, lstring.h
   and luaconf.h; musl's math.h, sched.h, sys/time.h, complex.h and features.h), and are
   written here in the main file, where the rule always read them.

   Nothing expands the macros, so Rule 2.5 reports each of them. */
#include <stdint.h>

#define PN_POINTER(t, p)     ((t *)(p))                 //@ R055
#define PN_SIZE_OF_PTR(t)    sizeof(t *)                //@ R055
#define PN_TEXT(s)           ("value: " s)              //@ R055
#define PN_APPLY(op, a, b)   ((uint32_t)(a) op (uint32_t)(b)) //@ R055
#define PN_AT_OP(op, x, y)   ((x)[0] op (y)[0])         //@ R055
#define PN_FIELD_OP(op, s, t) ((s)->count op (t)->count) //@ R055
#define PN_DECLARE(type, name) type name = 0            //@ R055
#define PN_LOCAL(type)       type pn_local = 0          //@ R055
#define PN_TYPEOF(x)         __typeof__(x) x            //@ R055
#define PN_COMPLEX(t)        _Complex t                 //@ R055
#define PN_EXTERN            extern                     //@ R055
#define PN_DECLARATION(dec)  PN_EXTERN dec              //@ R055

static int32_t not_expression(void);
static int32_t not_expression(void)
{
    return 0;
}
