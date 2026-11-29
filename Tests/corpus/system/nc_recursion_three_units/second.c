#include "chain.h"

uint32_t chain_second(uint32_t n)        //@ R016
{
    return (n == 0U) ? 0U : chain_third(n - 1U);
}
