/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ptr_fixed_arrays.c
* Description: Compliant case for MISRA C:2025 Rules 18.7, 18.8 and 18.10 (R128, R129, R131).
********************************************************************************
*/

/* R128 / R129 / R131 compliant: every array size is a constant expression, the last
   structure member has a size of its own rather than being a flexible array member,
   and a pointer to an array of constant size is outside Rule 18.10. */
struct Packet
{
    unsigned int  length;                   //@ R207
    unsigned char payload[64];              //@ R207
};

static int first_row(const int (*table)[4]); //@ R207 R207
static int first_row(const int (*table)[4]) //@ R207 R207
{
    return (*table)[0];
}

static int sum_fixed(void);                 //@ R207
static int sum_fixed(void)                  //@ R207
{
    int scratch[8];                         //@ R207
    int index = 0;                          //@ R207
    int total = 0;                          //@ R207

    for (index = 0; index < 8; index = index + 1)
    {
        scratch[index] = index;
        total          = total + scratch[index];
    }

    return total;
}
