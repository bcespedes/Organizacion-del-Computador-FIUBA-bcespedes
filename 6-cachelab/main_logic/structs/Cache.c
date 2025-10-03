#include <stdlib.h>
#include <stdbool.h>

#include "../headers/Cache.h"


Cache_t *newCache(
    unsigned cacheSizeBytes, 
    unsigned amountOfSets, 
    unsigned linesPerSet
) {
    Cache_t *cache          = malloc(sizeof(Cache_t));
    CacheLine_t ***table    = malloc(amountOfSets * sizeof(CacheLine_t **));

    cache -> cacheSizeBytes = cacheSizeBytes;
    cache -> amountOfSets   = amountOfSets;
    cache -> linesPerSet    = linesPerSet;
    cache -> bytesPerBlock  = cacheSizeBytes / (amountOfSets * linesPerSet);
    cache -> table          = table;

    for (unsigned i = 0; i < amountOfSets; i++) {
        table[i] = malloc(linesPerSet * sizeof(CacheLine_t *));
    }

    for (unsigned i = 0; i < amountOfSets; i++) {
        for (unsigned j = 0; j < linesPerSet; j++) {
            CacheLine_t *line = malloc(sizeof(CacheLine_t));

            line -> tag         = 0;
            line -> isValid     = false;
            line -> isDirty     = false;
            line -> lastUsed    = 0;

            table[i][j] = line;
        }
    }

    return cache;
}


int cacheFindLine(
    Cache_t     *cache, 
    unsigned    setIndex, 
    unsigned    tag
) {
    for (unsigned i = 0; i < cache -> linesPerSet; i++) {
        if (cache -> table[setIndex][i] -> tag == tag) {
            return i;
        }
    }
    return -1;
}


void destroyCache(Cache_t *cache) {
    for (unsigned i = 0; i < cache -> amountOfSets; i++) {
        for (unsigned j = 0; j < cache -> linesPerSet; j++) {
            free(cache -> table[i][j]);
        }   
    }

    for (unsigned i = 0; i < cache -> amountOfSets; i++) {
        free(cache -> table[i]);
    }

    free(cache -> table);

    free(cache);
}