#include <stddef.h>
#include <stdio.h>

#include "../headers/CacheResult.h"
#include "../headers/CacheMetrics.h"


void printVerbose(
    size_t          currentLine, 
    CacheResult_t   *result, 
    bool            isSingleLineCache
) {
    // 1. índice de la operación 
        printf("%zu ",  currentLine);

    // 2. identificador de caso
    if (result -> isHit) {
        printf("1 ");
    } else if (result -> isDirty) {
        printf("2b ");
    } else {
        printf("2a ");
    }

    // 3. cache index
        printf("%x ",   result -> setIndex);

    // 4. cache tag
        printf("%x ",   result -> tag);

    // 5. cache line
        printf("%d ",   result -> processedLineIndex);

    // 6. line tag
    if (result -> previousTag == -1) {
        printf("-1 ");
    } else {
        printf("%x ",   result -> previousTag);
    }

    // 7. valid bit
        printf("%d ",   result -> wasValid);

    // 8. dirty bit
        printf("%d",    result -> wasDirty);

    // 9. last used
    if (!isSingleLineCache) {
        printf(" %u\n", result -> lastUsed);
    } else {
        printf("\n");
    }
}


void printCacheMetrics(
    unsigned        cacheSizeBytes, 
    unsigned        linesPerSet, 
    unsigned        amountOfSets, 
    CacheMetrics_t  *metrics
) {
    unsigned cacheSizeKB = cacheSizeBytes / 1024;

    if (linesPerSet == 1) {
        printf("direct-mapped, %u sets, size = %uKB\n", amountOfSets, cacheSizeKB);
    } else {
        printf("%u-way, %u sets, size = %uKB\n",        linesPerSet, amountOfSets, cacheSizeKB);
    }

    size_t accesses = metrics -> loads + metrics -> stores;

        printf("loads %zu ",    metrics -> loads);
        printf("stores %zu ",   metrics -> stores);
        printf("total %zu\n",   accesses);

    size_t misses = metrics -> readMisses + metrics -> writeMisses;

        printf("rmiss %zu ",    metrics -> readMisses);
        printf("wmiss %zu ",    metrics -> writeMisses);
        printf("total %zu\n",   misses);

        printf("dirty rmiss %zu ",  metrics -> dirtyReadMisses);
        printf("dirty wmiss %zu\n", metrics -> dirtyWriteMisses);

        printf("bytes read %zu ",       metrics -> bytesReadFromMemory);
        printf("bytes written %zu\n",   metrics -> bytesWrittenInMemory);

        printf("read time %zu ",    metrics -> readTimeTotalCycles);
        printf("write time %zu\n",  metrics -> writeTimeTotalCycles);

    float readMissRate = (float)misses / accesses;

        printf("miss rate %.6f\n",  readMissRate);
}