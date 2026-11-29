/* R073 non-compliant: bit-fields whose type does not state its signedness, which
   Rule 6.1 forbids — whether the top bit is a sign bit is then implementation-defined,
   so the same field can read back negative on one compiler and positive on another. */
struct Flags
{
    int          mode : 4;      //@ R073
    char         tag  : 2;      //@ R073
    long         wide : 3;      //@ R073
    unsigned int spare : 4;
};

static int mode_of(const struct Flags* flags); //@ R207
static int mode_of(const struct Flags* flags) //@ R207
{
    return flags->mode;
}
