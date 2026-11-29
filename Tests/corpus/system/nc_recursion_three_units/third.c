#include "chain.h"

uint32_t chain_third(uint32_t n)         //@ R016
{
    return (n == 0U) ? 0U : chain_first(n - 1U);
}
