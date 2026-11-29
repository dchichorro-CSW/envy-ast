/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_macro_distinct.c
* Description: Compliant case for MISRA C:2025 Rule 5.4 (R066).
********************************************************************************
*/

/* R066 compliant: macro names that differ well inside the significant-character
   limit, and a function-like macro whose parameters are distinct from each other.
   The names below are long, but each pair separates at character 59 — comfortably
   before the 63 a C99 implementation must honour — so no toolchain can confuse
   them. Shortening the names is the fix the rule is really asking for. */

/*      123456789012345678901234567890123456789012345678901234567890123 <- 63    */
#define engine_exhaust_gas_temperature_sensor_bank_one_raw     1
#define engine_exhaust_gas_temperature_sensor_bank_one_scaled  2

#define CLAMP(value, low, high)  (((value) < (low)) ? (low) : (((value) > (high)) ? (high) : (value)))
#define SCALE(value, factor)     ((value) * (factor))

static int reading(int value);              //@ R207 R207
static int reading(int value)               //@ R207 R207
{
    return CLAMP(SCALE(value, 2), engine_exhaust_gas_temperature_sensor_bank_one_raw,
                 engine_exhaust_gas_temperature_sensor_bank_one_scaled);
}
