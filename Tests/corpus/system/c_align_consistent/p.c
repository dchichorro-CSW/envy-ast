/* R039 compliant: the same external object is aligned the same way here and in
   q.c, so its declarations agree. */
extern _Alignas(16) int table[32];   //@ R088 R207
_Alignas(16) int table[32];                 //@ R207
