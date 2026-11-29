/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_union_declared.c
* Description: Non-compliant case for MISRA C:2025 Rule 19.2 (R133).
********************************************************************************
*/

/* R133 non-compliant: unions. Nothing in the language records which member
   currently holds a valid value, and reading a member other than the one last
   written gives a value that is unspecified or implementation-defined depending on
   the members' relative widths — the discipline has to be maintained by hand.

   One finding per union definition, at the place that would have to change. */
union Reading   //@ R133
{
    unsigned int raw;                       //@ R207
    float        scaled;
};

union Tagless   //@ R133
{
    unsigned char bytes[4];                 //@ R207
    unsigned int  word;                     //@ R207
};

static unsigned int raw_of(const union Reading *reading); //@ R207
static unsigned int raw_of(const union Reading *reading) //@ R207
{
    return reading->raw;
}
