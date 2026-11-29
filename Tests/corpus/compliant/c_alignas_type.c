/* R037/R038 compliant: a single alignment specifier given as a type — it is not a
   zero integer constant, and there is only one. */
static _Alignas(double) int measurement;    //@ R207
