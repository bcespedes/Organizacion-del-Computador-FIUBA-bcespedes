#ifndef CACHE_METRICS_H 
#define CACHE_METRICS_H


#include <stddef.h>


typedef struct CacheMetrics {
    size_t loads;
    size_t stores;
    size_t readMisses;
    size_t writeMisses;
    size_t dirtyReadMisses;
    size_t dirtyWriteMisses;
    size_t bytesReadFromMemory;
    size_t bytesWrittenInMemory;
    size_t readTimeTotalCycles;
    size_t writeTimeTotalCycles;
} CacheMetrics_t;


CacheMetrics_t *newCacheMetrics();


#endif