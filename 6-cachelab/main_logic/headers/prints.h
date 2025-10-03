#ifndef PRINTS_H 
#define PRINTS_H 


#include <stddef.h>

#include "CacheMetrics.h"
#include "CacheResult.h"


void printVerbose(
    size_t          currentLine, 
    CacheResult_t   *result, 
    bool            isSingleLineCache
);

void printCacheMetrics(
    unsigned        cacheSizeBytes, 
    unsigned        linesPerSet, 
    unsigned        amountOfSets, 
    CacheMetrics_t  *metrics
);


#endif