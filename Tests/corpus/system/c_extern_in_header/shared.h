/* R087 compliant: the header declares the object 'extern' and one source file
   defines it, so every including unit refers to the same object. */
#ifndef MIND_THE_AST_CORPUS_EXTERN_H
#define MIND_THE_AST_CORPUS_EXTERN_H

extern int shared_counter;   //@ R207

extern int read_counter(void);   //@ R207

#endif
