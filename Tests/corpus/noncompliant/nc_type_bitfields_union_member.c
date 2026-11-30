/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_type_bitfields_union_member.c
* Description: Non-compliant case for MISRA C:2025 Rules 6.1, 6.2 and 6.3 (R073, R074, R075).
********************************************************************************
*/

/* R073 / R074 / R075 must-not-flag: every bit-field states its signedness — directly
   or through a typedef, which the rule permits — no named single-bit field is signed,
   and the bit-fields belong to a structure rather than to the union itself. Rule 6.3
   does not reach a structure that merely happens to be a union member.

   The union is what makes that exception testable, so it has to stay; Rule 19.2 flags
   the union itself, which is why this fixture is not in compliant/. */
typedef unsigned int Bits;   //@ R207

struct Control
{
    unsigned int enable  : 1;
    signed int   offset  : 4;
    _Bool        present : 1;
    Bits         mode    : 3;
};

union Storage   //@ R133
{
    struct Control control;
    unsigned int   whole;                   //@ R207
};

static unsigned int enabled_of(const union Storage* storage); //@ R207
static unsigned int enabled_of(const union Storage* storage) //@ R207
{
    return storage->control.enable;
}
