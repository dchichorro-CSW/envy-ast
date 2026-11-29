/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_macro_not_distinct.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.4 (R066).
********************************************************************************
*/

/* R066 non-compliant: pairs of macro names that agree for the first 63 characters,
   which is as many as a C99 implementation is obliged to treat as significant — so a
   conforming toolchain may take each pair for one name, and which definition applies
   is then undefined. The ruler above each pair counts the characters out. */

/*      123456789012345678901234567890123456789012345678901234567890123 <- 63    */
#define engine_exhaust_gas_temperature_sensor_reading_for_bank_one_value_raw     1
#define engine_exhaust_gas_temperature_sensor_reading_for_bank_one_value_scaled  2  //@ R066 R055

/*      123456789012345678901234567890123456789012345678901234567890123 <- 63    */
#define calibration_table_entry_for_the_secondary_injector_channel_two_index     3
#define calibration_table_entry_for_the_secondary_injector_channel_two_offset    4  //@ R066 R055

static int reading(void);                   //@ R207
static int reading(void)                    //@ R207
{
    return engine_exhaust_gas_temperature_sensor_reading_for_bank_one_value_raw +
           calibration_table_entry_for_the_secondary_injector_channel_two_index;
}
