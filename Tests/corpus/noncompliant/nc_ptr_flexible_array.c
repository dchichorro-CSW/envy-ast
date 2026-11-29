/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ptr_flexible_array.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.7 (R128).
********************************************************************************
*/

/* R128 non-compliant: declares a flexible array member, which Rule 18.7 forbids —
   the member has no size of its own, so sizeof measures something other than what
   the code appears to ask for and structure assignment copies none of the array. */
struct Packet
{
    unsigned int  length;                   //@ R207
    unsigned char payload[];   //@ R128 R207
};

struct Frame
{
    unsigned int count;                     //@ R207
    int          values[];     //@ R128 R207
};

/* A union that merely holds such a structure declares no flexible array member of
   its own — the structure does, and is reported at its own declaration. */
union Storage   //@ R133
{
    struct Packet packet;
    unsigned char bytes[128];               //@ R207
};

static unsigned int packet_length(const struct Packet* packet); //@ R207
static unsigned int packet_length(const struct Packet* packet) //@ R207
{
    return packet->length;
}
