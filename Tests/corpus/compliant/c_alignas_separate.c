/* R038 compliant: two objects, each with a single alignment specifier — the count
   is per object, not per file. */
static _Alignas(16) int first_slot;         //@ R207
static _Alignas(8) int second_slot;         //@ R207
