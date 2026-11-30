/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_switch_label_under_statement.c
* Description: Non-compliant case for MISRA C:2025 Rule 16.1 (R008).
********************************************************************************
*/

/* R008 non-compliant (Rule 16.1): a case or default label may stand only where the switch
   grammar writes one. Under an if or an else with no braces, or after an ordinary label, its
   nearest compound statement is still the switch body -- so Rule 16.2 does not report it --
   and it is still outside the grammar. */
#include <stdint.h>

static void use32(uint32_t x);
static void use32(uint32_t x)
{
    (void)x;
}

static void select_value(uint32_t x, uint32_t c);
static void select_value(uint32_t x, uint32_t c)
{
    switch (x)
    {
        case 1U:
            if (c != 0U)             //@ R001
        case 2U:                     //@ R008
                use32(2U);
            break;
        case 3U:
            if (c == 0U)
            {
                use32(3U);
            }
            else                     //@ R001
        default:                     //@ R008
                use32(4U);
            break;
    }

    switch (x)
    {
        case 1U:
            if (c > 2U)
            {
                goto again;          //@ R002
            }
            break;
        again:
        case 2U:                     //@ R008
            use32(2U);
            break;
        default:
            break;
    }
}
