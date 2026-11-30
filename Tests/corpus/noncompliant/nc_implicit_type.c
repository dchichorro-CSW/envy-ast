/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_implicit_type.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.1 (R082).
********************************************************************************
*/

/* R082 (8.1) — a declaration that states no type, so the language supplies int.

   A reader has to know that rule to know what was declared, and an omission that was a
   mistake looks exactly like one that was meant.

   Same story as R017: filed as undetectable because C99 makes implicit int a hard error,
   which it does — but Clang recovers with the int the language would have supplied, and
   what marks the declaration out is that **nothing was written where the type goes**.
   **This file does not compile cleanly, and that is the point of it.** */

static count = 0;                           //@ R082 R207

static rate = 3;                            //@ R082 R207

static compute(void);                       //@ R082 R207
static compute(void)                        //@ R082 R207
{
    return count + rate;
}

/* The four shapes this rule could not see until 2026-09-16. The check descended exactly one
   layer of type sugar -- a function's return type -- so anything with a second layer kept a
   written declarator above the omission and answered "the type is there". And a typedef is
   not a DeclaratorDecl at all, so it could not reach the check by any route. */

static *ptr_implicit;                       //@ R082 R207

static implicit_arr[4];                     //@ R082 R207

typedef plainint;                           //@ R082 R207

typedef (*pfi)(void);                       //@ R082

struct with_member
{
    const b;                                //@ R082 R207
};
