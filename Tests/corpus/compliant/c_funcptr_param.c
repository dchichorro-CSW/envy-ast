/* R025 compliant: a callback parameter is invoked, not a bare function name. */
typedef void (*fp_t)(void);
static void invoke(fp_t cb);
static void invoke(fp_t cb)
{
    cb();
}
