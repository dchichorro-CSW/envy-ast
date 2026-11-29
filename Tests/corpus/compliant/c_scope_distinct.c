/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_scope_distinct.c
* Description: Compliant case for MISRA C:2025 Rule 5.2 (R064).
********************************************************************************
*/

/* R064 compliant: the cases a looser reading of Rule 5.2 would report.

   The long names here separate at character 59, comfortably inside the 63 a C99
   implementation must honour. And the three pairs below are each distinct for a
   reason of their own:

     - a name repeated in a *different* scope is not this rule's business (it is
       Rule 5.3's, and the fixture keeps the inner one out of an outer one's way);
     - a name repeated in a different *name space* — a tag and an object — does not
       collide at all, because C keeps tags apart;
     - a declaration repeated for the *same* identifier is one identifier, not two
       that fail to be distinct. */

#include "c_scope_distinct.h"

/*             123456789012345678901234567890123456789012345678901234567890123 <- 63 */
static int     engine_exhaust_gas_temperature_sensor_for_bank_scaled = 0;   //@ R207

/* The same identifier, declared and then defined: one name, not two. */
int            total_samples = 0;   //@ R207

/* A tag and an object of the same name occupy different name spaces. */
struct sample_window { int width; };   //@ R207
static int     sample_window = 4;   //@ R207

static int sampled(void);   //@ R207

static int sampled(void)   //@ R207
{
    int        window = 1;   //@ R207

    {
        /* A different scope entirely, so the repetition is not Rule 5.2's. */
        int    other_window = 2;   //@ R207

        total_samples = window + other_window + sample_window;
    }

    return total_samples + engine_exhaust_gas_temperature_sensor_for_bank_raw +
           engine_exhaust_gas_temperature_sensor_for_bank_scaled;
}
