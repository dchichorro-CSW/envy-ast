/* R025 non-compliant: a function name passed as an argument without '&'. */
typedef void (*fp_t)(void);
static void handler(void);
static void handler(void) {}
static void install(fp_t cb);
static void install(fp_t cb) {}   //@ R057
static void run(void);
static void run(void)
{
    install(handler);  //@ R025
}
