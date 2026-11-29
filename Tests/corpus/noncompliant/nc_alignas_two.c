/* R038 non-compliant: two explicit alignment specifiers on one object. */
static _Alignas(16) _Alignas(8) int buffer_head;   //@ R038 R207
