#include <stdlib.h>

#include "../headers/CacheMetrics.h"


CacheMetrics_t *newCacheMetrics() {
    
    CacheMetrics_t *metrics = malloc(sizeof(CacheMetrics_t));

    metrics -> loads                    = 0;
    metrics -> stores                   = 0;
    metrics -> readMisses               = 0;
    metrics -> writeMisses              = 0;
    metrics -> dirtyReadMisses          = 0;
    metrics -> dirtyWriteMisses         = 0;
    metrics -> bytesReadFromMemory      = 0;
    metrics -> bytesWrittenInMemory     = 0;
    metrics -> readTimeTotalCycles      = 0;
    metrics -> writeTimeTotalCycles     = 0;

    return metrics;
}