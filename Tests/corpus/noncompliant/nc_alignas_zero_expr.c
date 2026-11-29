/* R037 non-compliant: the alignment expression evaluates to zero. */
static _Alignas(4 - 4) int slot;   //@ R037 R207
