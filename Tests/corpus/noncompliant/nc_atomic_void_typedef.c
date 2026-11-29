/* R112 non-compliant: the same thing reached through a typedef.
 *
 * Worth its own case because the diagnostic names the *underlying* type, so the
 * message says 'void' even though the source says 'nothing_t'. */
typedef void nothing_t;
_Atomic nothing_t shared_alias;   //@ R112 R042
