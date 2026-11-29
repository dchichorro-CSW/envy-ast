/* A header whose conditional is complete in itself. */
#ifndef COMPLETE_H
#define COMPLETE_H

#if defined(CO_ON)
#define COMPLETE_VALUE 1
#else
#define COMPLETE_VALUE 0
#endif

#endif
