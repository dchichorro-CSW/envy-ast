/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_param_declaration_edges.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.7 (R141).
********************************************************************************
*/

/* R141 non-compliant: parameters beside the declaration shapes c_pp_param_declarations.h
   holds, that ARE expressions or may be -- where each new exception ends.

   A qualifier makes the parameter before it a type and nothing else: the operand of
   the cast is still asked. A name after a "*" is a declarator only where a keyword of
   a declaration opens the type before it; after a ")", an "=", a "return" or a
   "sizeof" it is an operand. An attribute's own arguments are expressions. A
   bit-field's width is an expression, and a ":" does not delimit it.

   And three shapes that stay reported because the tokens cannot tell: `T *name` is `a
   * b`, `T (*name)[4]` is a call through `T`, and `name,` is an item of an
   initializer as readily as an enumerator -- fmt's FMT_POWERS_OF_10 and musl's
   strerror table are those very shapes as expressions. Only the expansion could tell,
   and the rule is judged at the definition: judging it at the expansion was not taken
   now, the user's decision of 2026-10-17. Nothing expands the macros, so Rule 2.5
   reports each. */
#include <stdint.h>

#define DE_CAST_OPERAND(T, p)    ((T const *) p)        //@ R055 R141
#define DE_DEREF_CAST(T, p)      (*(T volatile *) p)    //@ R055 R141
#define DE_SUM_AFTER(T, a, b)    ((T const) a + b)      //@ R055 R141

#define DE_SCALED(factor, p)     uint32_t de_scaled = (factor) * p  //@ R055 R141
#define DE_INDEX(N, M)           int32_t de_table[(N) * M]  //@ R055 R141
#define DE_DEREF(p)              sizeof (*p)            //@ R055 R141

#define DE_CALL_THROUGH(fp)      (*fp)(0)               //@ R055 R141
#define DE_RETURN_DEREF(p)       return (*p);           //@ R055 R141
#define DE_ASSIGN_DEREF(v, p)    v = (*p)               //@ R055 R141

#define DE_ALIGNED(N)            __attribute__((aligned(N * 2)))  //@ R055 R141
#define DE_ALIGNAS(N, T, name)   _Alignas(N + 1) T name //@ R055 R141
#define DE_VECTOR(N)             __attribute__((vector_size(N * 4)))  //@ R055 R141

#define DE_FIELD_WIDTH(T, name, n) T name : n;          //@ R055 R141
#define DE_FIELD_SUM(name, n)    uint32_t name : n + 1U;  //@ R055 R141
#define DE_FIELD_SHIFT(name, n)  uint32_t name : 1U << n;  //@ R055 R141

#define DE_PRODUCT(T, name)      T *name                //@ R055 R141
#define DE_ROWS(T, name)         T (*name)[4]           //@ R055 R141
#define DE_ITEM(name)            name,                  //@ R055 R141

static int32_t declaration_edges(void);
static int32_t declaration_edges(void)
{
    return 0;
}
