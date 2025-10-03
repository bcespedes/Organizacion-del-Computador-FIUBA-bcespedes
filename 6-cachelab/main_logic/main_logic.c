#define  _GNU_SOURCE


#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <assert.h>
#include <math.h>
#include <limits.h> // INT_MIN, INT_MAX
#include <stdbool.h>

#include "headers/main_logic.h"
#include "headers/cache_logic.h"
#include "headers/validations.h"
#include "headers/prints.h"
#include "enums/CacheOperation.h"


void cacheSim(
    FILE        *file, 
    unsigned    cacheSizeBytes, 
    unsigned    linesPerSet, 
    unsigned    amountOfSets, 
    bool        isVerbose, 
    unsigned    firstMemoryAccess, 
    unsigned    lastMemoryAccess
) {
    Cache_t         *cache      = newCache(cacheSizeBytes, amountOfSets, linesPerSet);
    CacheMetrics_t  *metrics    = newCacheMetrics();

    char *line              = NULL;
    size_t buffer           = 0;
    unsigned lineCounter    = 0;

    bool isSingleLineCache  = cache->linesPerSet == 1;

    while (getline(&line, &buffer, file) != -1) {
        CacheResult_t *result = parseOperationLine(line, cache, metrics, lineCounter);

        if (isVerbose && 
            lineCounter >= firstMemoryAccess && lineCounter <= lastMemoryAccess
        ) {
            printVerbose(lineCounter, result, isSingleLineCache);
        }
        
        free(result);
        lineCounter++;
    }

    printCacheMetrics(cacheSizeBytes, linesPerSet, amountOfSets, metrics);

    destroyCache(cache);
    free(metrics);
    free(line);
}


CacheResult_t *parseOperationLine(
    char            *line, 
    Cache_t         *cache, 
    CacheMetrics_t  *metrics,
    unsigned        operationNumber
) {
    unsigned    instructionAddress     = 0;
    char        operation              = '0';
    unsigned    accessedMemoryAddress  = 0;
    unsigned    bytesAccessed          = 0;
    char        *data                  = NULL;

    sscanf(
        line, 
        "0x%07x: %c 0x%08x %u %s", 
        &instructionAddress, &operation, &accessedMemoryAddress, &bytesAccessed, data
    );

    CacheOperation_t cacheOp = (operation == 'R') ? CACHE_READ : CACHE_WRITE;

    CacheResult_t *result = processCacheAccess(
        cache, metrics, cacheOp, accessedMemoryAddress, operationNumber
    );

    return result;
}