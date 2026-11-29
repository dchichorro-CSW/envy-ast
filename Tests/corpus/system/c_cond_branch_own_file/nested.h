/* A header that includes another inside a conditional of its own. */
#ifndef NESTED_H
#define NESTED_H

#ifdef CO_ON
#include "complete.h"
#define NESTED_VALUE 2
#else
#define NESTED_VALUE 0
#endif

#endif
