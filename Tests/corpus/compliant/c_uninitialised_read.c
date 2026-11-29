/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_uninitialised_read.c
* Description: Compliant case for MISRA C:2025 Rule 9.1 (R089).
********************************************************************************
*/

/* R089 compliant: every read of an automatic object happens after something has set it.
   These are the shapes a naive "declared without an initialiser" check would report and
   that the dataflow pass must not — which is why the rule delegates to an analysis that
   already knows about them rather than walking the graph here. */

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
static void fill(int* out);                 //@ R207
static void fill(int* out)                  //@ R207
{
    *out = 0;
}

static int set_before_read(void);           //@ R207
static int set_before_read(void)            //@ R207
{
    int value;                              //@ R207

    value = source();

    return value;
}

static int set_on_every_branch(int flag);   //@ R207 R207
static int set_on_every_branch(int flag)    //@ R207 R207
{
    int value;                              //@ R207

    if (flag > 0)
    {
        value = source();
    }
    else
    {
        value = 0;
    }

    return value;
}

static int set_by_every_case(int selector); //@ R207 R207
static int set_by_every_case(int selector)  //@ R207 R207
{
    int value;                              //@ R207

    switch (selector)
    {
    case 1:
        value = 10;
        break;

    default:
        value = 0;
        break;
    }

    return value;
}

static int filled_through_a_pointer(void);  //@ R207
static int filled_through_a_pointer(void)   //@ R207
{
    int value;                              //@ R207

    /* Taking the address of an object so a function can write it is how an
       out-parameter works; the object is set by the time it is read. */
    fill(&value);

    return value;
}

static void set_before_the_loop_reads_it(int count); //@ R207
static void set_before_the_loop_reads_it(int count) //@ R207
{
    int value = 0;                          //@ R207
    int index = 0;                          //@ R207

    for (index = 0; index < count; index++)
    {
        use(value);
        value = source();
    }
}
