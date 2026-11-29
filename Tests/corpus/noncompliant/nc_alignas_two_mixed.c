/* R038 non-compliant: two alignment specifiers — one an expression, one a type. */
static _Alignas(16) _Alignas(double) int gauge;   //@ R038 R207
