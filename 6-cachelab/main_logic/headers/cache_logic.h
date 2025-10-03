#ifndef CACHE_LOGIC_H 
#define CACHE_LOGIC_H


#include "Cache.h"
#include "CacheMetrics.h"
#include "CacheResult.h"
#include "../enums/CacheOperation.h"


CacheResult_t *processCacheAccess(
    Cache_t             *cache, 
    CacheMetrics_t      *metrics, 
    CacheOperation_t    operation, 
    unsigned            accessedMemoryAddress, 
    unsigned            operationNumber
);

void getSearchData(
    Cache_t             *cache, 
    unsigned            accessedMemoryAddress, 
    unsigned            *tag, 
    unsigned            *set
);

CacheResult_t *processCacheHit(
    Cache_t             *cache, 
    CacheMetrics_t      *metrics, 
    CacheOperation_t    operation, 
    unsigned            set, 
    unsigned            lineIndex, 
    unsigned            operationNumber
);

CacheResult_t *processCacheMiss(
    Cache_t             *cache, 
    CacheMetrics_t      *metrics, 
    CacheOperation_t    operation, 
    unsigned            set, 
    unsigned            tag, 
    unsigned            operationNumber
);

unsigned LRU(Cache_t *cache, unsigned set);

void countCycles(CacheLine_t *line, CacheMetrics_t *metrics, CacheOperation_t operation);


#endif