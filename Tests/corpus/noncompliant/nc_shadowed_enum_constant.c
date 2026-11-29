/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_shadowed_enum_constant.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.3 (R065).
********************************************************************************
*/

/* R065 (5.3) non-compliant: a block-scope object hiding an enumeration constant
   declared at file scope -- an ordinary identifier like any other, though its
   declaration context is the enumeration. Until 2026-10-17 the file-scope names this
   rule compares against left the constants out, here and in a structure's nested
   enumeration alike. */
#include <stdint.h>

enum mode { MODE_IDLE, MODE_RUN };

struct config
{
    enum level { LEVEL_LOW, LEVEL_HIGH } level;
};

static int32_t constants(void);
static int32_t constants(void)
{
    const int32_t MODE_IDLE  = 4;                      //@ R065
    const int32_t LEVEL_HIGH = 5;                      //@ R065
    int32_t       total      = MODE_IDLE + LEVEL_HIGH;

    {
        const int32_t MODE_RUN = 6;                    //@ R065

        total = total + MODE_RUN;
    }

    return total;
}
