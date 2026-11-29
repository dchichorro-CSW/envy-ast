#include "opt_a.h"
#include "opt_b.h"

int cfg = 0;   //@ R207

int use(void);   //@ R088 R207

int use(void)   //@ R207
{
    return cfg;
}
