/* R035 compliant: this is a definition, not a non-defining declaration — the
   initializer fixes the size implicitly, so 8.11 does not apply. */
static int palette[] = { 1, 2, 3, 4 };      //@ R207

static int first(void);                     //@ R207
static int first(void)                      //@ R207
{
    return palette[0];
}
