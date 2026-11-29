/* R016 non-compliant (Rule 17.2): a cycle of three functions, one in each of three units.
   The function that only enters the cycle is not in it and is not reported. */
#ifndef MIND_THE_AST_CORPUS_CHAIN_H
#define MIND_THE_AST_CORPUS_CHAIN_H

#include <stdint.h>

uint32_t chain_first(uint32_t n);
uint32_t chain_second(uint32_t n);
uint32_t chain_third(uint32_t n);
uint32_t chain_entry(uint32_t n);

#endif
