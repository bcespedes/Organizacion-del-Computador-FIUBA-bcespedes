#ifndef CACHESIM_H 
#define CACHESIM_H 


#include <stdbool.h>


bool isValidCacheArgs(int C, int E, int S);


bool isValidVerboseArgs(char *argv[], bool *isVerbose, int *n, int *m);


#endif