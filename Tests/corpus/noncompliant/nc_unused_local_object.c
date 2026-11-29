/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unused_local_object.c
* Description: Non-compliant case for MISRA C:2025 Rule 2.8 (R058).
********************************************************************************
*/

/* R058 (2.8) non-compliant: objects declared in a block that nothing in their function
   refers to, so each definition could be deleted and the program would still compile.
   The guideline asks that of any object, whatever its linkage; until 2026-10-17 only a
   file-scope one was asked. A name used only in a macro nobody expands, or only in code
   conditional compilation removes, is no reference -- and the macro nobody expands is
   Rule 2.5's finding (R055). An object marked 'unused' is still reported, as the
   file-scope half reports one: the attribute says the author knows, which is what a
   deviation records. The attribute is Dir 1.2's (R202). */
#include <stdint.h>

#define USES_HIDDEN() (hidden)   //@ R055

static int32_t produce(void);
static int32_t produce(void)
{
    return 3;
}

static int32_t work(int32_t input);
static int32_t work(int32_t input)
{
    int32_t                never;                    //@ R058
    int32_t                initialised = 7;          //@ R058
    static int32_t         s_kept;                   //@ R058
    volatile int32_t       sampled;                  //@ R058
    int32_t                hidden = 0;               //@ R058
    const int32_t          side   = produce();       //@ R058
    int32_t                marked __attribute__((unused));            //@ R058 R202
    static int32_t         s_marked __attribute__((unused));          //@ R058 R202
    const int32_t          kept_marked __attribute__((unused)) = 4;   //@ R058 R202
    int32_t                result = input;

    {
        int32_t inner = 1;                           //@ R058
    }

#if 0
    never = result;
#endif

    return result;
}
