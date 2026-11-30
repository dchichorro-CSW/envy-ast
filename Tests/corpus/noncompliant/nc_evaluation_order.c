/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_evaluation_order.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.2 (R117).
********************************************************************************
*/

/* R117 non-compliant: an expression whose value, or what it leaves behind, depends
   on an order the compiler is free to choose. Most operators may take their operands
   in any order, so an object touched twice in one stretch of an expression can end up
   with either of two values and the code says nothing about which. */
static volatile int g_port;                 //@ R207
static volatile int g_status;               //@ R207

static int take(int first, int second);     //@ R207 R207 R207
static int take(int first, int second)      //@ R207 R207 R207
{
    return first + second;
}

static int drive(int seed);                 //@ R207 R207
static int drive(int seed)                  //@ R207 R207
{
    int index = seed;                       //@ R207
    int total = 0;                          //@ R207
    int table[4];                           //@ R207

    table[0] = 0;
    table[1] = 0;
    table[2] = 0;
    table[3] = 0;

    /* Modified twice with nothing between: which one survives is not fixed. */
    total = take(index++, index++); //@ R117 R118

    /* Read in one argument and modified in another: whether the read sees the old
       value or the new one is not fixed. */
    total = total + take(index++, index); //@ R117 R118

    /* The same in one expression: the subscript reads what the other operand is
       changing, and that read is no part of what gets stored. */
    table[index] = index++; //@ R117 R118

    /* Two volatile objects read in one expression: the order the two registers are
       read in is unspecified. */
    total = total + g_port + g_status; //@ R117

    return total + table[0];
}
