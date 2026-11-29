/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_uninitialised_read.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.1 (R089).
********************************************************************************
*/

/* R089 non-compliant: an object with automatic storage duration read before anything
   has set it. The value is indeterminate, and where the type has a trap representation
   the read itself is undefined rather than merely unpredictable.

   Only reads the dataflow pass can *prove* are reported — one that happens on every
   path, one that happens whenever a named branch is taken, and the self-initialising
   form. A read the analysis cannot decide either way is passed over; that is where this
   rule's undecidability lives, and guessing would report correct code. */

static void use(int value);                 //@ R207
static void use(int value)                  //@ R207
{
    static int sink;                        //@ R207
    sink = value;
}
static int source(void);                    //@ R207
static int source(void)                     //@ R207
{
    return 1;
}

static int always_unset(void);              //@ R207
static int always_unset(void)               //@ R207
{
    int value;                              //@ R207

    return value; //@ R089
}

static void unset_on_a_branch(int flag);    //@ R207
static void unset_on_a_branch(int flag)     //@ R207
{
    int value;                              //@ R207

    if (flag > 0)
    {
        value = source();
    }

    /* Whenever the branch above is not taken, this reads an unset object. */
    use(value); //@ R089
}

static int reads_itself(void);              //@ R207
static int reads_itself(void)               //@ R207
{
    int value = value + 1; //@ R089 R207

    return value;
}
