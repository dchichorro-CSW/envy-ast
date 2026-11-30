/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_type_bitfield_union.c
* Description: Non-compliant case for MISRA C:2025 Rule 6.3 (R075).
********************************************************************************
*/

/* R075 non-compliant: bit-fields declared directly as union members, which Rule 6.3
   forbids — how a bit-field is allocated within its storage unit is
   implementation-defined, so overlaying one with the union's other members gives a
   layout that cannot be reasoned about portably. */
union Register   //@ R133
{
    unsigned int whole;                     //@ R207
    unsigned int enable : 1;    //@ R075
    unsigned int mode   : 3;    //@ R075
    unsigned int spare  : 4;    //@ R075
};

static unsigned int whole_value(const union Register* reg); //@ R207
static unsigned int whole_value(const union Register* reg) //@ R207
{
    return reg->whole;
}
