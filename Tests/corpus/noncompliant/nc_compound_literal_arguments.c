/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_compound_literal_arguments.c
* Description: Non-compliant case for MISRA C:2025 Rules 9.2 and 9.3 (R090, R091).
********************************************************************************
*/

/* R090 (Rule 9.2) and R091 (Rule 9.3) non-compliant: compound literals where a value is
   wanted -- an argument, a returned value and an assigned one. '{ 0U }' is not Rule 9.3's
   '{ 0 }', which is the digit alone, so a partly given array is reported there too
   (73.4). */
#include <stdint.h>

struct pair
{
    uint32_t first;
    uint32_t second;
};

static uint32_t first_of(const uint32_t *values);
static uint32_t first_of(const uint32_t *values)
{
    return values[ 0 ];
}

static struct pair make(uint32_t value);
static struct pair make(uint32_t value)
{
    return ((const struct pair[ 1 ]){ value, value })[ 0 ];                    //@ R090
}

static uint32_t use(void);
static uint32_t use(void)
{
    const uint8_t *bytes;

    bytes = (const uint8_t[ 8 ]){ 0U };                                        //@ R091

    return first_of((const uint32_t[ 3 ]){ 7U }) + make(1U).second + bytes[ 0 ];  //@ R091
}
