/* R025 non-compliant: a function name assigned to a pointer without '&'. */
typedef void (*fp_t)(void);
static void target(void);
static void target(void) {}
static void setup(void);
static void setup(void)
{
    fp_t p = target;  //@ R025
    p();
}
