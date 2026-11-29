/* Declares shared_grid with an explicit alignment; the definition matches it. */
#ifndef MIND_THE_AST_CORPUS_GRID_H
#define MIND_THE_AST_CORPUS_GRID_H

extern _Alignas(16) int shared_grid[4];   //@ R207

#endif
