/* R046 compliant: an atomic scalar has no members to access directly; reading and
   writing it as a whole is fine. */
static _Atomic int g_counter;

static void bump(void);
static void bump(void)
{
    g_counter = g_counter + 1;
}
