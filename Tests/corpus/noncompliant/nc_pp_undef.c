/* R139 non-compliant: removes macro definitions, which Rule 20.5 advises against —
   the set of macros in force then depends on position in the file. */
#define BUFFER_LIMIT 128
#define RETRY_LIMIT  3

#undef BUFFER_LIMIT   //@ R139
#undef RETRY_LIMIT    //@ R139

#define BUFFER_LIMIT 256

#undef BUFFER_LIMIT   //@ R139

static int placeholder(int value);          //@ R207 R207
static int placeholder(int value)           //@ R207 R207
{
    return value;
}
