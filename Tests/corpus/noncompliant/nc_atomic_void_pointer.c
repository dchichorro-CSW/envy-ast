/* R112 non-compliant: a pointer to atomic void.
 *
 * The form the guideline's rationale is really about — the Standard gives an
 * atomic void no size or alignment, so this pointer cannot be assumed to share a
 * representation with a pointer to any other atomic type. */
_Atomic void* shared_handle;   //@ R112 R042
