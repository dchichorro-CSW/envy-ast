/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: beta.c
* Description: Source file of the whole-program case nc_external_not_distinct.
********************************************************************************
*/

/* The second external name. 'sensor_reading_from_the_forward_scaled' differs from
   'sensor_reading_from_the_forward_raw' only past character 31. */

/*      1234567890123456789012345678901 <- 31      */
extern int sensor_reading_from_the_forward_scaled;   //@ R088 R207
int        sensor_reading_from_the_forward_scaled = 2; //@ R207

extern int sensor_reading_from_the_forward_raw;   //@ R088 R207

extern int beta_value(void);   //@ R088 R207

int beta_value(void)                        //@ R207
{
    return sensor_reading_from_the_forward_scaled + sensor_reading_from_the_forward_raw;
}
