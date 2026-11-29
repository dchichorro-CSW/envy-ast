/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_macro_parameters_not_distinct.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.4 (R066).
********************************************************************************
*/

/* R066 non-compliant: one macro whose own two parameters agree for the first 63
   characters. An outright duplicate is a constraint violation the compiler rejects,
   so this is the only form of the defect that can reach a tool: two names that are
   different to the compiler in hand, and one name to any implementation that stops
   at the limit the C Standard sets.

   Written on a single line on purpose — a continuation would put the expectation
   marker on a spliced line, and line splicing happens before comments are removed. */

/*           123456789012345678901234567890123456789012345678901234567890123 <- 63 */
#define SPAN(measured_pressure_reading_from_the_forward_manifold_sensor_input_low, measured_pressure_reading_from_the_forward_manifold_sensor_input_high) ((measured_pressure_reading_from_the_forward_manifold_sensor_input_high) - (measured_pressure_reading_from_the_forward_manifold_sensor_input_low))  //@ R066

static int span(int low, int high);         //@ R207 R207 R207
static int span(int low, int high)          //@ R207 R207 R207
{
    return SPAN(low, high);
}
