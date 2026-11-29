/* R046 non-compliant: writing a member of an atomic struct directly with '.'. */
typedef struct
{
    unsigned char a;                        //@ R207
    unsigned char b;                        //@ R207
} pair_t;

static _Atomic pair_t g_state;

static void set_b(void);
static void set_b(void)
{
    g_state.b = 43U;   //@ R046
}
