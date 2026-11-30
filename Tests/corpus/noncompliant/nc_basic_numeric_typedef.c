/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_basic_numeric_typedef.c
* Description: Non-compliant case for MISRA C:2025 Dir 4.6 (R207).
********************************************************************************
*/

/* R207 (Dir 4.6) non-compliant: a typedef that gives a basic numerical type a name
   saying nothing of its width. The directive's first exception lets a basic type appear
   in a typedef so that the width-stating names can be built; a name chosen for what the
   value means rather than how wide it is hides the implementation's choice instead of
   recording it. Objects declared with these types are not reported again -- the typedef
   is the one place the basic type was written. */
#include <stdint.h>

#define NATIVE_INT int

typedef int                     speed_value_t;     //@ R207
typedef unsigned long           tick_count_t;      //@ R207
typedef volatile unsigned short status_reg_t;      //@ R207
typedef NATIVE_INT              native_count_t;    //@ R207
typedef signed char             delta_t;           //@ R207

static speed_value_t  s_speed;
static tick_count_t   s_ticks;
static status_reg_t   s_status;
static native_count_t s_native;
static delta_t        s_delta;

static int32_t total(void);
static int32_t total(void)
{
    return (int32_t)s_speed + (int32_t)s_ticks + (int32_t)s_status + (int32_t)s_native +
           (int32_t)s_delta;
}
