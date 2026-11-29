/* R041 compliant: process is declared once, here, and this header is included by
   both its definition and its caller. */
#ifndef MIND_THE_AST_CORPUS_API_H
#define MIND_THE_AST_CORPUS_API_H

int process(int x);   //@ R207 R207

#endif
