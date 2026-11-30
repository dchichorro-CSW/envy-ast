/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_scope_not_distinct.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.2 (R064).
********************************************************************************
*/

/* R064 non-compliant: pairs of identifiers declared in the same scope and the same
   name space that agree for the first 63 characters — as many as a C99 implementation
   is obliged to treat as significant. Each pair is a different scope or name space, so
   between them they exercise every place the rule reaches.

   Note the first pair is *not* two external identifiers: one is static. Where both
   have external linkage the rule stands aside and Rule 5.1 takes over. */

#include "nc_scope_not_distinct.h"

/*             123456789012345678901234567890123456789012345678901234567890123 <- 63 */
static int     engine_exhaust_gas_temperature_sensor_reading_for_bank_one_value_scaled;   //@ R064 R207

/* The tag name space, at file scope. */
struct         accumulated_sample_count_since_the_last_calibration_cycle_began_a { int m; };   //@ R207
struct         accumulated_sample_count_since_the_last_calibration_cycle_began_b { int m; };   //@ R064 R207

/* The member name space — one per structure, so these are compared only with each
   other and not with anything outside the braces. */
struct readings
{
    int        measured_pressure_from_the_forward_manifold_channel_input_value_low;   //@ R207
    int        measured_pressure_from_the_forward_manifold_channel_input_value_high;   //@ R064 R207
};

static int sampled(void);   //@ R207

static int sampled(void)   //@ R207
{
    /* Block scope, ordinary name space. */
    int        measured_pressure_from_the_forward_manifold_channel_input_value_low  = 1;   //@ R207
    int        measured_pressure_from_the_forward_manifold_channel_input_value_high = 2;   //@ R064 R207

    return measured_pressure_from_the_forward_manifold_channel_input_value_low +
           measured_pressure_from_the_forward_manifold_channel_input_value_high +
           engine_exhaust_gas_temperature_sensor_reading_for_bank_one_value_raw +
           engine_exhaust_gas_temperature_sensor_reading_for_bank_one_value_scaled;
}
