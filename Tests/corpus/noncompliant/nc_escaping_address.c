/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_escaping_address.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 non-compliant: the address of an object that will cease to exist, stored
   somewhere that outlives it. Once the object's lifetime ends the address is
   indeterminate, and reading it back is undefined however careful the use looks. */
static int* g_kept;                         //@ R207

static int* leak_local(void);               //@ R207
static int* leak_local(void)                //@ R207
{
    int local = 0;                          //@ R207

    return &local; //@ R127
}

static int* leak_array(void);               //@ R207
static int* leak_array(void)                //@ R207
{
    int buffer[4];                          //@ R207

    buffer[0] = 0;

    return buffer; //@ R127
}

struct Frame
{
    int width;                              //@ R207
};

static int* leak_member(void);              //@ R207
static int* leak_member(void)               //@ R207
{
    struct Frame frame;

    frame.width = 0;

    return &frame.width; //@ R127
}

static void keep_local(void);
static void keep_local(void)
{
    int local = 0;                          //@ R207

    g_kept = &local; //@ R127
}
