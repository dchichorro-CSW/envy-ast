/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ess_increment_category.c
* Description: Non-compliant case for MISRA C:2025 Rule 10.1 (R096).
********************************************************************************
*/

/* R096 (10.1) non-compliant: ++ and -- applied to the categories their row of the table
   DOES restrict -- a Boolean (rationale 3) and an enumeration (rationale 5) -- which the
   change that let a character through had to leave reported. */
#include <stdbool.h>
#include <stdint.h>

enum colour
{
    RED,
    GREEN,
    BLUE
};

static int32_t steps(bool flag, enum colour shade);
static int32_t steps(bool flag, enum colour shade)
{
    bool        b = flag;
    enum colour e = shade;

    b++;                                            //@ R096
    e--;                                            //@ R096
    ++e;                                            //@ R096

    return b ? 1 : 0;
}

static int32_t use(void);
static int32_t use(void)
{
    return steps(true, GREEN);
}
