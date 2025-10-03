#ifndef MAIN_LOGIC_H 
#define MAIN_LOGIC_H 


#include <stdio.h>
#include <stdbool.h>

#include "Cache.h"
#include "CacheMetrics.h"
#include "CacheResult.h"
#include "../enums/CacheOperation.h"


void cacheSim(
    FILE        *file, 
    unsigned    cacheSizeBytes, 
    unsigned    linesPerSet, 
    unsigned    amountOfSets, 
    bool        isVerbose, 
    unsigned    firstMemoryAccess, 
    unsigned    lastMemoryAccess
);

CacheResult_t *parseOperationLine(
    char            *line, 
    Cache_t         *cache, 
    CacheMetrics_t  *metrics, 
    unsigned        operationNumber
);


#endif