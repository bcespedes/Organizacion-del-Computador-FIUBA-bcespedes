#ifndef CACHE_RESULT_H 
#define CACHE_RESULT_H


#include <stdbool.h>


typedef struct CacheResult {
    bool        isHit;
    bool        isDirty;
    unsigned    setIndex;
    unsigned    tag;
    unsigned    processedLineIndex;
    int         previousTag;            // can be -1
    bool        wasValid;
    bool        wasDirty;
    unsigned    lastUsed;
} CacheResult_t;


CacheResult_t *newCacheResult();


#endif