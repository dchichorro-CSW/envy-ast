/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_type_bitfield_signed_one.c
* Description: Non-compliant case for MISRA C:2025 Rule 6.2 (R074).
********************************************************************************
*/

/* R074 non-compliant: named bit-fields one bit wide with a signed type, which Rule
   6.2 forbids — the single bit is the sign bit, so such a field can hold nothing but
   zero and minus one, never the value one the code appears to store. The plainly
   typed one also breaks Rule 6.1, since its signedness is not stated. */
struct Status
{
    signed int  ready   : 1;   //@ R074
    signed char armed   : 1;   //@ R074
    int         enabled : 1;   //@ R073 R074
    signed int  level   : 3;
};

static int is_ready(const struct Status* status); //@ R207
static int is_ready(const struct Status* status) //@ R207
{
    return status->ready;
}
