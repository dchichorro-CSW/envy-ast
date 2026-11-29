/* R037/R038 compliant: a single explicit, non-zero alignment specifier, and an
   object with no alignment specifier at all. */
static _Alignas(16) int aligned_slot;       //@ R207
static int plain_slot;                      //@ R207
