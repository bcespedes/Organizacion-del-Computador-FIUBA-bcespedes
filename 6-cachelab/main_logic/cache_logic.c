#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

#include "headers/cache_logic.h"
#include "headers/CacheResult.h"
#include "headers/CacheMetrics.h"
#include "enums/CacheOperation.h"
#include "headers/Cache.h"


const int CACHE_HIT_CYCLES               = 1;

const int CACHE_CLEAN_MISS_CYCLES        = 1;

const int CACHE_DIRTY_MISS_CYCLES        = 1;
const int CACHE_DIRTY_MISS_MULTIPLIER    = 2;

const int CACHE_PENALTY_CYCLES           = 100;


CacheResult_t *processCacheAccess(
    Cache_t             *cache, 
    CacheMetrics_t      *metrics, 
    CacheOperation_t    operation, 
    unsigned            accessedMemoryAddress, 
    unsigned            operationNumber
) {
    CacheResult_t *result;

    unsigned tag, set;
    getSearchData(cache, accessedMemoryAddress, &tag, &set);

    int lineIndex = cacheFindLine(cache, set, tag);

    if (lineIndex != -1) {
        result = processCacheHit(cache, metrics, operation, set, lineIndex, operationNumber); 
    } else {
        result = processCacheMiss(cache, metrics, operation, set, tag, operationNumber);
    }

    result -> isHit     = (lineIndex != -1);
    result -> setIndex  = set;
    result -> tag       = tag;

    if (operation == CACHE_WRITE) {
        metrics -> stores++;
    } else {
        metrics -> loads++;
    }

    return result;
}


void getSearchData(
    Cache_t     *cache, 
    unsigned    accessedMemoryAddress, 
    unsigned    *tag, 
    unsigned    *set
) {
    unsigned B = (unsigned) log2(cache -> bytesPerBlock);
    unsigned S = (unsigned) log2(cache -> amountOfSets);

    *tag =  accessedMemoryAddress >> (S + B);
    *set = (accessedMemoryAddress >> B) & ((1 << S) - 1);
}


CacheResult_t *processCacheHit(
    Cache_t             *cache, 
    CacheMetrics_t      *metrics, 
    CacheOperation_t    operation, 
    unsigned            set, 
    unsigned            lineIndex,
    unsigned            operationNumber
) {
    CacheResult_t   *result   = newCacheResult();
    CacheLine_t     *line     = cache -> table[set][lineIndex];

    result -> tag                   = line -> tag;
    result -> processedLineIndex    = lineIndex;
    result -> wasValid              = line -> isValid;
    result -> wasDirty              = line -> isDirty;
    result -> lastUsed              = line -> lastUsed;
    result -> previousTag           = line -> tag;

    if (operation == CACHE_WRITE) {
        line -> isDirty = true;
        metrics -> writeTimeTotalCycles += CACHE_HIT_CYCLES;
    } else {
        metrics -> readTimeTotalCycles  += CACHE_HIT_CYCLES;
    }
        
    line -> lastUsed = operationNumber;

    return result;
}


CacheResult_t *processCacheMiss(
    Cache_t             *cache, 
    CacheMetrics_t      *metrics, 
    CacheOperation_t    operation, 
    unsigned            set, 
    unsigned            tag,
    unsigned            operationNumber
) {
    CacheResult_t *result   = newCacheResult();
    unsigned lineIndex      = 0;

    if (cache -> linesPerSet > 1) {
        lineIndex = LRU(cache, set);
    }

    CacheLine_t *line = cache -> table[set][lineIndex];
    
    countCycles(line, metrics, operation);

    result -> tag                   = tag;
    result -> processedLineIndex    = lineIndex;
    result -> wasValid              = line -> isValid;
    result -> wasDirty              = line -> isDirty;
    result -> lastUsed              = line -> lastUsed;
    result -> isDirty               = result -> wasDirty;

    if (line -> isValid) {
        result -> previousTag = line -> tag;
    } else {
        result -> previousTag = -1;
    }

    if (operation == CACHE_WRITE) {
        metrics -> writeMisses++;
        if (line -> isDirty) {
            metrics -> dirtyWriteMisses++;
        }
    } else {
        metrics -> readMisses++;
        if (line -> isDirty) {
            metrics -> dirtyReadMisses++;
        }
    }
    
    line -> tag         = tag;
    line -> isValid     = true;
    line -> lastUsed    = operationNumber;

    if (line -> isDirty) {
        metrics -> bytesWrittenInMemory += cache -> bytesPerBlock;
        line -> isDirty = false;
    }

    if (operation == CACHE_WRITE) {
        line -> isDirty = true;
    }
        
    metrics -> bytesReadFromMemory += cache -> bytesPerBlock;

    return result;
}


unsigned LRU(Cache_t *cache, unsigned set) {

    unsigned lruIndex       = 0;
    unsigned minLastUsed    = cache -> table[set][0] -> lastUsed;

    if (!(cache -> table[set][0] -> isValid)) {
        return 0;
    }

    for (unsigned i = 1; i < cache -> linesPerSet; i++) {
        CacheLine_t *line = cache -> table[set][i];

        if (!(line -> isValid)) {
            return i;
        }
        if (line -> lastUsed < minLastUsed) {
            minLastUsed = line -> lastUsed;
            lruIndex = i;
        }
    }

    return lruIndex;
}


void countCycles(
    CacheLine_t         *line, 
    CacheMetrics_t      *metrics, 
    CacheOperation_t    operation
) {
    int cleanCycles = CACHE_CLEAN_MISS_CYCLES + CACHE_PENALTY_CYCLES;
    int dirtyCycles = CACHE_DIRTY_MISS_CYCLES + CACHE_DIRTY_MISS_MULTIPLIER * CACHE_PENALTY_CYCLES;
    
    bool isClean    = !line -> isValid || (line -> isValid && !line -> isDirty);

    if (operation == CACHE_WRITE) {
        if (isClean) {
            metrics -> writeTimeTotalCycles += cleanCycles;
        } else {
            metrics -> writeTimeTotalCycles += dirtyCycles;
        }
    } else {
        if (isClean) {
            metrics -> readTimeTotalCycles  += cleanCycles;
        } else {
            metrics -> readTimeTotalCycles  += dirtyCycles;
        }
    }
}