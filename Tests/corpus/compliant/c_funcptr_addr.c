/* R025 compliant: a function's address is taken explicitly with '&'. */
typedef void (*fp_t)(void);
static void worker(void);
static void worker(void) {}
static void wire(void);
static void wire(void)
{
    fp_t p = &worker;
    p();
}
