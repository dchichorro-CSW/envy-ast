/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_param_mixed_use.c
* Description: Compliant case for MISRA C:2025 Rule 20.12 (R146).
********************************************************************************
*/

/* R146 (Rule 20.12) — the macro shape that looks like the defect and is not one, and
   the reason the question has to be asked at the expansion rather than at the
   definition.

   SCALE uses its parameter both as an operand of ## and on its own, which is exactly
   the shape nc_pp_param_mixed_use.c reports. It is MISRA's own COMPLIANT example, and
   what makes it compliant is what it is invoked with: 'speed' is an ordinary
   identifier, so the parameter is not subject to further macro replacement and the two
   uses cannot mean two different things. Judging the replacement list alone reported
   this, which is a common and correct idiom.

   R144 still fires and is expected: Rule 20.10 says the pasting operator should not be
   used at all, whatever it is used on. */

#include <stdint.h>

#define SCALE(X)  ((X) * X ## _scale)      //@ R144

static int32_t scaled(void);
static int32_t scaled(void)
{
    int32_t speed       = 3;
    int32_t speed_scale = 7;

    return SCALE(speed);
}

static int32_t placeholder(void);
static int32_t placeholder(void)
{
    return scaled();
}
