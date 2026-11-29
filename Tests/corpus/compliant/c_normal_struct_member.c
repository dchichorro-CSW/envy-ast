/* R046 compliant: member access on an ordinary, non-atomic struct is fine. */
typedef struct
{
    int a;                                  //@ R207
    int b;                                  //@ R207
} cfg_t;

static cfg_t g_cfg;

static void set_a(int v);                   //@ R207
static void set_a(int v)                    //@ R207
{
    g_cfg.a = v;
}
