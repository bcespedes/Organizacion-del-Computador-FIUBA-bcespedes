#include <stdlib.h>

#include "../headers/CacheResult.h"


CacheResult_t *newCacheResult() {

    CacheResult_t *result = malloc(sizeof(CacheResult_t));

    result -> isHit                 = false;
    result -> isDirty               = false;
    result -> setIndex              = 0;
    result -> tag                   = 0;
    result -> processedLineIndex    = 0;
    result -> previousTag           = -1;
    result -> wasValid              = false;
    result -> wasDirty              = false;
    result -> lastUsed              = 0;

    return result;
}