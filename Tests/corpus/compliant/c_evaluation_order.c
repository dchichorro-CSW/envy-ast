/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_evaluation_order.c
* Description: Compliant case for MISRA C:2025 Rule 13.2 (R117).
********************************************************************************
*/

/* R117 compliant: no object is touched twice in one stretch of an expression, and
   where an object is both read and modified the read is what computes the value
   being stored — which is the amplification's own exception. */
/* The registers are unsigned: Rule 10.1 gives a bitwise operator only essentially
   unsigned operands, and the masking line below is the register idiom this file is
   here to show. Each read into a signed object is then cast, which is the form Rule
   10.5 permits and Rule 10.3 asks for. */
#include <stdint.h>

static volatile uint32_t g_port;
static volatile uint32_t g_status;

static int take(int first, int second);     //@ R207 R207 R207
static int take(int first, int second)      //@ R207 R207 R207
{
    return first + second;
}

static int drive(int seed);                 //@ R207 R207
static int drive(int seed)                  //@ R207 R207
{
    int index  = seed;                      //@ R207
    int total  = 0;                         //@ R207
    int port   = 0;                         //@ R207
    int status = 0;                         //@ R207

    /* Read and modified, and the read computes what is stored. */
    index = index + 1;

    /* The standard's own compliant register form: one read, one modification, and
       the read is part of the value written back. */
    g_port = g_port & 0x80U;

    /* Each register is read into an object of its own before they are combined. */
    port   = (int)g_port;
    status = (int)g_status;
    total  = port + status;

    /* The conditional operator is one of the four the language sequences: the
       condition is evaluated and then one arm, so the two register reads below
       never happen in the same stretch and their order is not in question. */
    total = total + (int)((index > 0) ? g_port : g_status);

    /* Two reads of one object are not a modification, so nothing here depends on
       which is evaluated first. */
    total = total + take(index, index);

    return total + index;
}
