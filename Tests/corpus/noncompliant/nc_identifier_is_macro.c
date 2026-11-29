/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_identifier_is_macro.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.5 (R067).
********************************************************************************
*/

/* R067 non-compliant: identifiers that are not distinct from a macro name this unit
   defines. Three shapes, and the second is the one the rule goes out of its way to
   cover.

   1. The standard's own case: a function-like macro's name reused as an object. The
      declaration is not macro-expanded, because the name is not followed by '(', so
      the identifier really does survive preprocessing.
   2. A name released by #undef. The rule applies "regardless of whether the
      definition is still in force", and a reader meeting the name mid-file is exactly
      who it protects. (The #undef is Rule 20.5's defect and is marked for it.)
   3. Two names that agree over every significant character. */

#define Sum(x, y)  ((x) + (y))   //@ R055

/*      123456789012345678901234567890123456789012345678901234567890123 <- 63    */
#define accumulated_sample_count_since_the_last_calibration_cycle_began_a   1

#define SCRATCH(v)  ((v) * 2)

static int Sum;   //@ R067 R207

static int totals(int accumulated_sample_count_since_the_last_calibration_cycle_began_b);   //@ R067 R207 R207
static int totals(int accumulated_sample_count_since_the_last_calibration_cycle_began_b)    //@ R067 R207 R207
{
    Sum = accumulated_sample_count_since_the_last_calibration_cycle_began_a +
          accumulated_sample_count_since_the_last_calibration_cycle_began_b;

    return Sum;
}

#undef  SCRATCH   //@ R139

static int SCRATCH = 3;   //@ R067 R207

static int scratch_value(void);             //@ R207
static int scratch_value(void)              //@ R207
{
    return SCRATCH;
}
