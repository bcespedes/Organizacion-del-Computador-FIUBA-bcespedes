#ifndef VALIDATIONS_H 
#define VALIDATIONS_H 


#include <stdbool.h>


bool isPowerOfTwo(int num);

bool isInteger(const char *str);

bool canCreateValidCache(int cacheSizeBytes, int linesPerSet, int amountOfSets);


#endif